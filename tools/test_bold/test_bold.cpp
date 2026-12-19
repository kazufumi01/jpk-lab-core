// jpk::flat::boldTerms の境界ケース（0.1.22）。ASan で範囲外アクセスが無いことと、結果の正しさを確かめる。
#include <juce_audio_utils/juce_audio_utils.h>
#include "JpkFlat.h"
using jpk::flat::boldTerms;
static int fails = 0;
static void check (const char* name, const juce::String& got, const juce::String& want)
{
    const bool ok = got == want;
    if (! ok) ++fails;
    std::printf ("%s %s%s\n", ok ? "ok  " : "FAIL", name, ok ? "" : (juce::String (" got=[") + got + "] want=[" + want + "]").toRawUTF8());
}
int main()
{
    using SA = juce::StringArray;
    check ("basic",            boldTerms ("Turn Gain up", SA { "Gain" }), "Turn **Gain** up");
    check ("empty string",     boldTerms ("", SA { "Gain" }), "");
    check ("no terms",         boldTerms ("Turn Gain up", SA {}), "Turn Gain up");
    check ("empty term",       boldTerms ("abc", SA { "" }), "abc");
    check ("same length",      boldTerms ("Gain", SA { "Gain" }), "**Gain**");
    check ("term longer",      boldTerms ("Gai", SA { "Gain" }), "Gai");
    check ("tail partial 1",   boldTerms ("Turn Gai", SA { "Gain" }), "Turn Gai");
    check ("tail partial 2",   boldTerms ("xxG", SA { "Gain" }), "xxG");
    check ("tail exact",       boldTerms ("Turn Gain", SA { "Gain" }), "Turn **Gain**");
    check ("repeat",           boldTerms ("Gain Gain", SA { "Gain" }), "**Gain** **Gain**");
    check ("adjacent",         boldTerms ("GainGain", SA { "Gain" }), "**GainGain**");
    check ("overlap self",     boldTerms ("aaaa", SA { "aa" }), "**aaaa**");
    check ("longest first",    boldTerms ("Output Gain", SA { "Gain", "Output Gain" }), "**Output Gain**");
    check ("no nesting",       boldTerms ("Output Gain on", SA { "Output", "Output Gain" }), "**Output Gain** on");
    check ("multi term",       boldTerms ("Mix and Drive", SA { "Mix", "Drive" }), "**Mix** and **Drive**");
    check ("japanese",         boldTerms (juce::String (juce::CharPointer_UTF8 ("ゲインを上げる")), SA { juce::String (juce::CharPointer_UTF8 ("ゲイン")) }),
                                juce::String (juce::CharPointer_UTF8 ("**ゲイン**を上げる")));
    check ("japanese tail",    boldTerms (juce::String (juce::CharPointer_UTF8 ("上げるゲイ")), SA { juce::String (juce::CharPointer_UTF8 ("ゲイン")) }),
                                juce::String (juce::CharPointer_UTF8 ("上げるゲイ")));
    check ("case differs",     boldTerms ("gain", SA { "Gain" }), "gain");
    // 末尾が操作名の先頭と部分一致する文を総当たり（全接頭辞 × 複数の前置き）
    for (const juce::String term : { "Gain", "Output Gain", "Threshold" })
        for (const juce::String pre : { "", "x", "Turn ", "Set the " })
            for (int n = 0; n <= term.length(); ++n)
            {
                const auto s = pre + term.substring (0, n);
                const auto r = boldTerms (s, SA { term });
                const bool full = (n == term.length());
                const auto want = full ? pre + "**" + term + "**" : s;
                check ((term + "|" + pre + "|" + juce::String (n)).toRawUTF8(), r, want);
            }
    std::printf ("fails=%d\n", fails);
    return fails == 0 ? 0 : 1;
}
