// jpk-lab-core 0.1.12 — EqCore.h / SpectrumAnalyzer.h tests
#include "EqCore.h"
#include "SpectrumAnalyzer.h"
#include <cstdio>
#include <cstring>
#include <random>
#include <vector>
static int fails = 0;
static void check (bool ok, const char* name, double v = 0) { std::printf ("%s  %s  (%g)\n", ok ? "PASS" : "FAIL", name, v); if (! ok) ++fails; }

int main()
{
    std::mt19937 rng (7); std::normal_distribution<float> nd (0.0f, 0.1f);
    for (double fs : { 44100.0, 48000.0, 96000.0 })
    {
        // T1: flat = bit-identical (also with Q/freq set)
        jpk::eq::Core c (fs); jpk::eq::Params p; for (auto& b : p.b) { b.gainDb = 0.004; b.freq = 1000; b.q = 2; } c.set (p);
        std::vector<float> l (4096), r (4096), l0, r0; for (auto& v : l) v = nd (rng); for (auto& v : r) v = nd (rng); l0 = l; r0 = r;
        c.process (l.data(), r.data(), 4096);
        check (l == l0 && r == r0, "T1 flat is bit-identical");
        // T2: measured gain of a +6 dB peak at 1 kHz Q 2 against the formula (noise through the core, spectrum analyser)
        jpk::eq::Core c2 (fs); p = {}; p.b[1].freq = 1000; p.b[1].gainDb = 6.0; p.b[1].q = 2.0; p.b[2].freq = 4000; p.b[2].gainDb = -5.0; p.b[2].q = 1.0;
        p.b[0].freq = 100; p.b[0].gainDb = 4.0; p.b[0].q = 0.7; p.b[3].freq = 8000; p.b[3].gainDb = -3.0; p.b[3].q = 0.7; c2.set (p);
        jpk::SpectrumAnalyzer sa, sb; sa.prepare (fs, 3.0); sb.prepare (fs, 3.0);
        for (int k = 0; k < (int) (fs * 12 / 512); ++k)
        {
            std::vector<float> a (512), b (512); for (auto& v : a) v = nd (rng); b = a; auto b2 = a;
            c2.process (b.data(), b2.data(), 512);
            sa.push (a.data(), 512); sb.push (b.data(), 512);
        }
        double worst = 0;
        for (double f : { 50.0, 100.0, 300.0, 1000.0, 1500.0, 4000.0, 8000.0, 12000.0 })
        {
            const double e = 1.0 / 3.0; const double meas = jpk::SpectrumAnalyzer::toDb (sb.energy (f * std::pow (2, -e / 2), f * std::pow (2, e / 2))) - jpk::SpectrumAnalyzer::toDb (sa.energy (f * std::pow (2, -e / 2), f * std::pow (2, e / 2)));
            const double ref = jpk::eq::responseDb (p, fs, f);
            worst = std::max (worst, std::abs (meas - ref));
        }
        check (worst < 0.8, "T2 measured response matches formula (dB, 1/3-oct)", worst);
        // T3: sine reads ~0 dBFS peak bin energy
        jpk::SpectrumAnalyzer s3; s3.prepare (fs, 0.5); std::vector<float> sn (8192); const double f0 = 1000.0;
        for (int k = 0; k < 20; ++k) { for (int i = 0; i < 8192; ++i) sn[(size_t) i] = (float) std::sin (2 * 3.14159265 * f0 * (double) (k * 8192 + i) / fs); s3.push (sn.data(), 8192); }
        const double e = jpk::SpectrumAnalyzer::toDb (s3.energy (900, 1100));
        check (std::abs (e - 1.76) < 0.4, "T3 full-scale sine: bin-sum energy = 1.76 dB (Hann ENBW 1.5)", e);
        // T4: smoothing — no NaN, moves toward target
        jpk::eq::Core c4 (fs); jpk::eq::Params q; c4.set (q); std::vector<float> a (2048, 0.3f), b (2048, 0.3f);
        q.b[1].gainDb = 12.0; q.b[1].freq = 800; q.b[1].q = 3; c4.set (q);
        for (int k = 0; k < 20; ++k) c4.process (a.data(), b.data(), 2048);
        bool fin = true; for (float v : a) fin = fin && std::isfinite (v);
        check (fin, "T4 finite after a parameter jump");
        // T5: responseDb at flat = 0
        check (std::abs (jpk::eq::responseDb (jpk::eq::Params {}, fs, 1000)) < 1e-12, "T5 flat response = 0");
    }
    std::printf (fails ? "FAILED %d\n" : "ALL OK\n", fails);
    return fails ? 1 : 0;
}
