// VU calibration test: 0 VU = ref dBFS RMS of a sine (sine peak = ref + 3.01 dB). Ballistics (300 ms to 99 %) must not change.
// Usage: test_vu            -> prints the table and checks
//        BRIDGE=1 (compile -DWITH_BRIDGE -I<MeterBridge>/Source) also measures the MSN010 copy (bridge::VU).
#include "MeterDSP.h"
#ifdef WITH_BRIDGE
#include "BridgeDSP.h"
#endif
#include <cstdio>
#include <random>

template <class V> struct Probe
{
    V v[1];
    explicit Probe (double fs) { v[0].prepare (fs); }
};

static const double kFs = 48000.0;

// returns steady-state VU in dB re (-18 dBFS) and the time (s) for the needle to reach 99 % of its final value
template <class V, class Gen>
static void measure (Gen gen, double& vuDbOut, double& t99, double refDb = -18.0)
{
    V vu; vu.prepare (kFs);
    const int n = (int) (6.0 * kFs);
    std::vector<double> trace ((size_t) n);
    for (int i = 0; i < n; ++i) { vu.process (gen (i)); trace[(size_t) i] = vu.value(); }
    double m = 0; const int a = (int) (4.0 * kFs); for (int i = a; i < n; ++i) m += trace[(size_t) i]; m /= (n - a);
    vuDbOut = 20.0 * std::log10 (m / std::pow (10.0, refDb / 20.0));
    t99 = -1; for (int i = 0; i < n; ++i) if (trace[(size_t) i] >= 0.99 * m) { t99 = i / kFs; break; }
}

struct Pink   // Paul Kellet, scaled to a target RMS afterwards
{
    std::mt19937 rng { 12345 }; std::normal_distribution<double> nd { 0.0, 1.0 };
    double b0 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, b5 = 0, b6 = 0;
    double next()
    {
        const double w = nd (rng);
        b0 = 0.99886 * b0 + w * 0.0555179; b1 = 0.99332 * b1 + w * 0.0750759; b2 = 0.96900 * b2 + w * 0.1538520;
        b3 = 0.86650 * b3 + w * 0.3104856; b4 = 0.55000 * b4 + w * 0.5329522; b5 = -0.7616 * b5 - w * 0.0168980;
        const double p = b0 + b1 + b2 + b3 + b4 + b5 + b6 + w * 0.5362; b6 = w * 0.115926; return p;
    }
};

static int fails = 0;
static void check (const char* what, double got, double want, double tol)
{
    const bool ok = std::abs (got - want) <= tol;
    std::printf ("  %-44s got %+7.2f  want %+7.2f ±%.2f  %s\n", what, got, want, tol, ok ? "ok" : "FAIL");
    if (! ok) ++fails;
}

template <class V> static void suite (const char* name)
{
    std::printf ("== %s\n", name);
    std::printf ("  %-30s | %8s | %6s\n", "signal", "VU [dB]", "t99 [s]");
    double vu, t;
    const double twoPi = 6.283185307179586;
    auto sine = [&] (double rmsDb) { const double A = std::pow (10.0, rmsDb / 20.0) * std::sqrt (2.0); return [=] (int i) { return A * std::sin (twoPi * 1000.0 * i / kFs); }; };
    measure<V> (sine (-18.0), vu, t); std::printf ("  %-30s | %+8.2f | %6.3f\n", "1 kHz sine -18 dBFS RMS", vu, t); const double v18 = vu, t18 = t;
    measure<V> (sine (-21.0), vu, t); std::printf ("  %-30s | %+8.2f | %6.3f\n", "1 kHz sine -21 dBFS RMS", vu, t); const double v21 = vu;
    measure<V> (sine (-15.0), vu, t); std::printf ("  %-30s | %+8.2f | %6.3f\n", "1 kHz sine -15 dBFS RMS", vu, t); const double v15 = vu;
    // pink noise normalised to -18 dBFS RMS (measured over 60 s)
    { Pink p; double s = 0; const int N = (int) (60 * kFs); for (int i = 0; i < N; ++i) { const double x = p.next(); s += x * x; }
      const double g = std::pow (10.0, -18.0 / 20.0) / std::sqrt (s / N);
      Pink q; measure<V> ([&] (int) { return g * q.next(); }, vu, t); std::printf ("  %-30s | %+8.2f | %6.3f\n", "pink noise -18 dBFS RMS", vu, t); }
    const double vp = vu;
    check ("sine -18 RMS reads 0 VU", v18, 0.0, 0.05);
    check ("sine -21 RMS reads -3 VU", v21, -3.0, 0.05);
    check ("sine -15 RMS reads +3 VU", v15, 3.0, 0.05);
    check ("pink -18 RMS (avg-rectified ~ -1 dB vs RMS)", vp, -1.0, 0.6);
    check ("ballistics t99 (300 ms)", t18, 0.300, 0.03);
}

int main()
{
    suite<meter::VU> ("jpk-lab-core meter::VU (MeterDSP.h)");
#ifdef WITH_BRIDGE
    suite<bridge::VU> ("MSN010 bridge::VU (BridgeDSP.h)");
#endif
    std::printf (fails ? "FAILED (%d)\n" : "ALL OK\n", fails);
    return fails ? 1 : 0;
}
