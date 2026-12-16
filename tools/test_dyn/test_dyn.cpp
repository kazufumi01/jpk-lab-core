// jpk-lab-core 0.1.6 — Compressor.h / DynMeter.h checks (no JUCE needed).
// build: c++ -std=c++17 -O2 -I<core>/src -I<CompAnatomyLab2_dev>/Source test_dyn.cpp -o test_dyn && ./test_dyn
#include "Compressor.h"
#include "DynMeter.h"
#include "CompCore.h"     // reference: comp::Core of CompAnatomyLab2
#include <cstdio>
#include <cstring>
#include <random>

static int bad = 0;
static void check (const char* what, bool ok, double a = 0, double b = 0)
{ std::printf ("  %-58s %s  (%g, %g)\n", what, ok ? "OK" : "FAIL", a, b); if (! ok) ++bad; }

static void drums (std::vector<float>& L, double fs, double bpm, double sec, double kick = 0.5, double snare = 0.3)
{
    const double ioi = 60.0 / bpm; const size_t N = (size_t) (fs * sec);
    L.assign (N, 0.0f); std::mt19937 rg (2); std::uniform_real_distribution<float> u (-1, 1);
    for (size_t i = 0; i < N; ++i)
    {
        const double t = std::fmod ((double) i / fs, ioi), t2 = std::fmod ((double) i / fs + ioi, 2 * ioi);
        double v = kick * std::exp (-t * 14) * std::sin (6.2831853 * 60 * t);
        if (t2 < 0.3) v += snare * std::exp (-t2 * 20) * u (rg);
        L[i] = (float) v;
    }
}

int main()
{
    // ---- T1: transparent ------------------------------------------------------------------------------------
    std::printf ("T1 transparent (ratio 1:1, makeup 0)\n");
    for (double fs : { 44100.0, 48000.0, 96000.0 })
        for (int bs : { 1, 7, 64, 480, 2048 })
        {
            std::vector<float> L; drums (L, fs, 100, 2.0); std::vector<float> R (L.size()), oL (L.size()), oR (L.size());
            for (size_t i = 0; i < L.size(); ++i) R[i] = L[i] * 0.8f;
            jpk::dyn::Params p; p.threshold = -30; p.ratio = 1.0; p.makeup = 0; p.attack = 3; p.release = 50; p.knee = 12;
            jpk::dyn::Core c (fs); c.set (p);
            for (size_t i = 0; i < L.size(); i += (size_t) bs)
            { const int n = (int) std::min<size_t> ((size_t) bs, L.size() - i); c.run (L.data() + i, R.data() + i, oL.data() + i, oR.data() + i, n); }
            const bool same = std::memcmp (L.data(), oL.data(), L.size() * 4) == 0 && std::memcmp (R.data(), oR.data(), R.size() * 4) == 0;
            char s[96]; std::snprintf (s, sizeof s, "bit exact %g Hz, block %d", fs, bs); check (s, same);
        }

    // ---- T2: identical to comp::Core -------------------------------------------------------------------------
    std::printf ("T2 same as comp::Core (CompAnatomyLab2)\n");
    struct S { double thr, ratio, att, rel, knee, mk; } sets[] { { -18, 3, 10, 150, 6, 3 }, { -20, 4, 30, 100, 6, 0 }, { -24, 2, 1, 300, 0, 0 }, { -12, 6, 50, 50, 12, 2 }, { -30, 20, 0.1, 10, 24, -6 } };
    for (auto& s : sets)
    {
        const double fs = 48000; std::vector<float> L; drums (L, fs, 100, 4.0);
        const size_t N = L.size(); std::vector<float> R (L), a (N), b (N), c (N), d (N), g1 (N), g2 (N);
        comp::Params cp; cp.threshold = s.thr; cp.ratio = s.ratio; cp.attack = s.att; cp.release = s.rel; cp.knee = s.knee; cp.makeup = s.mk;
        jpk::dyn::Params jp; jp.threshold = s.thr; jp.ratio = s.ratio; jp.attack = s.att; jp.release = s.rel; jp.knee = s.knee; jp.makeup = s.mk;
        comp::Core c1 (fs); c1.set (cp); comp::Taps t1; t1.gr = g1.data(); c1.run (L.data(), R.data(), a.data(), b.data(), (int) N, nullptr, nullptr, t1);
        jpk::dyn::Core c2 (fs); c2.set (jp); jpk::dyn::Taps t2; t2.gr = g2.data(); c2.run (L.data(), R.data(), c.data(), d.data(), (int) N, nullptr, nullptr, t2);
        double dg = 0, dout = 0; for (size_t i = 0; i < N; ++i) { dg = std::max (dg, (double) std::abs (g1[i] - g2[i])); dout = std::max (dout, (double) std::abs (a[i] - c[i])); }
        char w[96]; std::snprintf (w, sizeof w, "thr %g ratio %g att %g rel %g", s.thr, s.ratio, s.att, s.rel); check (w, dg <= 1e-6 && dout <= 1e-6, dg, dout);
    }

    // ---- T4: sample rate independence ------------------------------------------------------------------------
    std::printf ("T4 sample-rate independence (GRpk, 95th percentile of 10 ms peaks)\n");
    double pk[3]; int k = 0;
    for (double fs : { 44100.0, 48000.0, 96000.0 })
    {
        std::vector<float> L; drums (L, fs, 100, 10.0); const size_t N = L.size(); std::vector<float> R (L), oL (N), oR (N), g (N);
        jpk::dyn::Params p; p.threshold = -20; p.ratio = 4; p.attack = 30; p.release = 100; p.knee = 6; p.makeup = 0;
        jpk::dyn::Core c (fs); c.set (p); jpk::dyn::Taps t; t.gr = g.data();
        jpk::dyn::DynMeter m; m.prepare (fs, 6.0);
        for (size_t i = 0; i < N; i += 480) { const int n = (int) std::min<size_t> (480, N - i); c.run (L.data() + i, R.data() + i, oL.data() + i, oR.data() + i, n, nullptr, nullptr, jpk::dyn::Taps { g.data() + i }); m.push (L.data() + i, R.data() + i, oL.data() + i, oR.data() + i, g.data() + i, n); }
        const auto r = m.result(); pk[k++] = r.grPk;
        std::printf ("    %6.0f Hz: GRpk %.2f dB, avg %.2f, active %.0f %%, RANGE in %.1f out %.1f\n", fs, r.grPk, r.grAvg, r.activePct, r.rangeIn, r.rangeOut);
    }
    check ("GRpk differs by <= 0.1 dB across 44.1 / 48 / 96 kHz", std::abs (pk[0] - pk[1]) <= 0.1 && std::abs (pk[2] - pk[1]) <= 0.1, pk[0] - pk[1], pk[2] - pk[1]);

    // ---- T6: monotonic head-through / recovery ---------------------------------------------------------------
    std::printf ("T6 head-through vs Attack, recovery vs Release (100 BPM kick + snare, 48 kHz)\n");
    const double fs = 48000, ioi = 0.6; std::vector<float> L; drums (L, fs, 100, 16 * ioi); const size_t N = L.size();
    std::vector<uint64_t> hits; for (int b = 0; b < 16; ++b) hits.push_back ((uint64_t) std::llround (b * ioi * fs));
    auto run = [&] (double att, double rel, double thr, double ratio)
    {
        std::vector<float> R (L), oL (N), oR (N), g (N);
        jpk::dyn::Params p; p.threshold = thr; p.ratio = ratio; p.attack = att; p.release = rel; p.knee = 6; p.makeup = 0;
        jpk::dyn::Core c (fs); c.set (p); jpk::dyn::DynMeter m; m.prepare (fs, 6.0);
        for (size_t i = 0; i < N; i += 480) { const int n = (int) std::min<size_t> (480, N - i); c.run (L.data() + i, R.data() + i, oL.data() + i, oR.data() + i, n, nullptr, nullptr, jpk::dyn::Taps { g.data() + i }); m.push (L.data() + i, R.data() + i, oL.data() + i, oR.data() + i, g.data() + i, n); }
        return m.onsets (hits);
    };
    double prev = -1; bool mono = true; const double atts[] { 0.5, 1, 3, 10, 30, 50 };
    for (double a : atts) { const auto r = run (a, 150, -22, 4); std::printf ("    attack %4.1f ms: head-through %.2f (hits %d)\n", a, r.headThrough, r.hits); if (! r.valid || r.headThrough > 1.0 || (prev >= 0 && r.headThrough > prev + 1e-4)) mono = false; prev = r.headThrough; }
    check ("head-through falls monotonically as Attack grows", mono);
    prev = -1; mono = true; const double rels[] { 50, 100, 200, 300, 400, 600 };
    for (double rl : rels) { const auto r = run (30, rl, -20, 4); std::printf ("    release %3.0f ms: recovery %.2f dB (hits %d)\n", rl, r.recoveryDb, r.hits); if (! r.valid || (prev >= 0 && r.recoveryDb < prev - 1e-4)) mono = false; prev = r.recoveryDb; }
    check ("recovery GR rises monotonically as Release grows", mono);

    std::printf (bad ? "\n%d FAILED\n" : "\nALL OK\n", bad);
    return bad ? 1 : 0;
}
