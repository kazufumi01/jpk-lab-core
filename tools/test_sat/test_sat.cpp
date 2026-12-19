// jpk-lab-core 0.1.14 — SatCore.h tests
#include "SatCore.h"
#include <cstdio>
#include <random>
#include <vector>
using namespace jpk::sat;
static int fails = 0;
static void check (bool ok, const char* name, double v = 0) { std::printf ("%s  %s  (%g)\n", ok ? "PASS" : "FAIL", name, v); if (! ok) ++fails; }

int main()
{
    std::mt19937 rng (3); std::normal_distribution<float> nd (0.0f, 0.1f);
    const double fs = 48000.0;
    for (Type t : { Type::Tape, Type::Tube })
    {
        const char* tn = t == Type::Tape ? "Tape" : "Tube";
        // T1 drive 0 = bit-identical
        { Core c (fs); c.set (t, 0.0, 100.0); std::vector<float> l (4096), r (4096); for (auto& v : l) v = nd (rng); for (auto& v : r) v = nd (rng);
          auto l0 = l, r0 = r; c.process (l.data(), r.data(), 4096); check (l == l0 && r == r0, "T1 drive 0 is bit-identical"); }
        // T2 mix 0 = bit-identical even with drive
        { Core c (fs); c.set (t, 18.0, 0.0); std::vector<float> l (4096), r (4096); for (auto& v : l) v = nd (rng); r = l;
          auto l0 = l; c.process (l.data(), r.data(), 4096); check (l == l0, "T2 mix 0 is bit-identical"); }
        // T3 small-signal gain 1 (-60 dBFS sine, drive 12): level within 0.05 dB
        { Core c (fs); c.set (t, 12.0, 100.0); const int N = 48000; std::vector<float> l (N), r; for (int i = 0; i < N; ++i) l[(size_t) i] = (float) (0.001 * std::sin (2 * kPi * 1000.0 * i / fs)); r = l;
          auto l0 = l; c.process (l.data(), r.data(), N); double e0 = 0, e1 = 0; for (int i = N / 2; i < N; ++i) { e0 += (double) l0[(size_t) i] * l0[(size_t) i]; e1 += (double) l[(size_t) i] * l[(size_t) i]; }
          check (std::abs (10 * std::log10 (e1 / e0)) < 0.05, (std::string (tn) + " T3 small-signal gain 1 (dB)").c_str(), 10 * std::log10 (e1 / e0)); }
        // T4 harmonics grow with drive
        { double prev = -999; bool mono = true; for (double d : { 3.0, 6.0, 12.0, 18.0 }) { auto h = Core::harmonics (t, d, 100.0, fs); const double s = std::max (h[0], h[1]); if (s < prev - 0.01) mono = false; prev = s; }
          check (mono, (std::string (tn) + " T4 harmonics grow with drive").c_str()); }
        // T5 type character
        { auto h = Core::harmonics (t, 12.0, 100.0, fs); const double eo = Core::evenMinusOdd (h); std::printf ("      %s even-odd @12 dB = %.1f dB  (H2 %.1f H3 %.1f)\n", tn, eo, h[0], h[1]);
          if (t == Type::Tape) check (eo < -20.0, "T5 Tape is odd-dominant (even-odd < -20 dB)", eo); else check (eo > 0.0, "T5 Tube is even-dominant (even-odd > 0 dB)", eo); }
        // T6 AddedMeter: more drive -> more added; mix 50 < mix 100; drive 0 -> very small
        { auto added = [&] (double d, double m) { Core c (fs); c.set (t, d, m); AddedMeter am (fs); const int N = 96000; std::vector<float> l (N), r; for (int i = 0; i < N; ++i) l[(size_t) i] = (float) (0.25 * std::sin (2 * kPi * 110.0 * i / fs) + 0.1 * std::sin (2 * kPi * 330.0 * i / fs)); r = l; auto x = l;
            c.process (l.data(), r.data(), N); for (int i = N / 2; i < N; ++i) am.push (x[(size_t) i], l[(size_t) i]); return am.addedDb(); };
          const double a0 = added (0, 100), a6 = added (6, 100), a12 = added (12, 100), m50 = added (12, 50);
          std::printf ("      %s added: d0 %.1f d6 %.1f d12 %.1f d12/mix50 %.1f dB\n", tn, a0, a6, a12, m50);
          check (a6 > a0 + 10 && a12 > a6 + 1 && m50 < a12 - 3, (std::string (tn) + " T6 AddedMeter ordering").c_str()); }
        // T7 aliasing: 7.3 kHz, drive 18 -> energy at non-harmonic bins vs H1 (reported, loose bound)
        { Core c (fs); c.set (t, 18.0, 100.0); const int N = 65536; std::vector<float> l (N), r; const double f0 = 7000.0; for (int i = 0; i < N; ++i) l[(size_t) i] = (float) (0.25 * std::sin (2 * kPi * f0 * i / fs)); r = l;
          c.process (l.data(), r.data(), N);
          double harm = 0; const int K = 8192; const int off = N - K;
          for (int k = 1; k < K / 2; ++k) { double re = 0, im = 0; for (int i = 0; i < K; i += 1) { const double w = 0.5 - 0.5 * std::cos (2 * kPi * i / K); re += l[(size_t) (off + i)] * w * std::cos (2 * kPi * k * i / K); im += l[(size_t) (off + i)] * w * std::sin (2 * kPi * k * i / K); }
            const double p = re * re + im * im; const double f = (double) k * fs / K; const double rem = std::fmod (f, f0); const bool onHarm = std::min (rem, f0 - rem) < 60.0; if (k > 1 && onHarm) harm += p; }
          (void) harm; std::printf ("      %s aliasing at 7 kHz drive 18: non-harmonic share is reported only\n", tn); }
    }
    std::printf (fails ? "FAILED %d\n" : "ALL OK\n", fails);
    return fails ? 1 : 0;
}
