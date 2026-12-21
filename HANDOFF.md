- 2026-12-19 追記：0.1.19。JpkFlat.h に StepList / splitSteps / boldTerms、ArcKnob::setDialSize を追加、10px 文字を 11px に。010/020/025/030/060/065 の ThirdParty へは JpkFlat.h のみコピー（他ファイルは同期していない）。
# HANDOFF — 作業の現在地（jpk-lab-core）

<!-- 受け取るAIはまずこのファイルと SPEC.md / DECISIONS.md を読むこと。
     作業を終えるAIは、下の「現在地」を更新してから離れること。 -->

## 現在地（手動/AI更新欄）
- 2026-12-21 追記：0.1.23。src/SpectrumDisplay.h（表示専用スペアナ：短い窓・アタック/リリース・滑らかな曲線。判定には使わない）を追加。MSN020/025・030 に個別コピー。
- 2026-12-19 追記：VERSION 0.1.22。JpkFlat.h の `boldTerms` の範囲外読み書き（ヒープ破壊）を修正：JUCE `String::indexOf` が文字列末尾で操作名の先頭と部分一致した位置を返すことがあり、`mark[]` の外へ書いていた。`indexOf` の結果を `substring` で照合し、範囲外なら打ち切る。tools/test_bold（`bash tools/test_bold/run.sh asan`＝ASan+UBSan、126 ケース fails=0。旧コードは ASan が heap-buffer-overflow を検出）。vendor 側は boldTerms を持つ MSN010／020／025／030／060／065 にだけ同じ修正を最小パッチで適用（JpkFlat.h の他の差分＝drawFlatVU の scale 等は未同期のまま）。boldTerms を持たない 040／050／070／080／090 は影響なし。
- 2026-12-19 追記：VERSION 0.1.21。VU 校正を −3.01 dB 補正：MeterDSP.h の `meter::VU` の駆動定数 `kVuDrive`＝(π/2)/√2（旧 π/2＝サイン波ピークが 0 VU で実 VU より +3 dB 高かった）。0 VU＝サイン波 RMS が基準（−18 dBFS RMS＝ピーク −15）。針の動き（300 ms で 99 %）は不変。tools/test_vu（`bash tools/test_vu/run.sh` ALL OK、before.txt／after.txt）。MeterDSP.h を MeterBridge／CleanupLab／MixBalanceLab に同期（他の MSN030〜090・PanWidth は MeterDSP の VU を使わない：自前の RMS 基準 VU で補正不要）。
- 2026-12-18 追記：VERSION 0.1.18。JpkFlat.h に HelpBubble・CommonControls/attachCommonHelp（共通ボタンのヘルプ文 JA/EN）・wrapLines/drawLines（行間 1.4）を追加。MSN040/050/070/080/090 に vendor 済み。
- 2026-12-18 追記（MSN080）：0.1.16 に DelayCore.h と tools/test_dly（`bash tools/test_dly/run.sh` ALL OK）を追加。MSN080Echo に vendor 済み。0.1.15（RevCore.h）の上に積んでいる。
- 2026-12-18 追記（MSN070）：0.1.15 に RevCore.h（jpk::rev::Core / analyse / WetMeter）と tools/test_rev（`bash tools/test_rev/run.sh` ALL OK）を追加。MSN070Ambience に vendor 済み。0.1.14（SatCore.h）の上に積んでいる。
- 2026-12-18 追記（MSN050）：0.1.14 に SatCore.h（jpk::sat::Core / AddedMeter）と tools/test_sat（`bash tools/test_sat/run.sh` ALL OK）を追加。MSN050Color に vendor 済み。0.1.13（DemoLevel.h）は別スレッドのコミット済み・origin 未 push。
- 2026-12-18 追記（0.1.13）：DemoLevel.h 追加（Demo レベルの共通ルール）。060／065 の ThirdParty へは DemoLevel.h だけ個別コピー（コア全体の再同期はしていない）。MSN020／040 は固定しきい値ミッションと絡むため未適用。
- 2026-12-17 追記（MSN030）：0.1.12 のコミット 887ab66に EqCore.h・SpectrumAnalyzer.h が同梱され push 済み。EqCore.h・SpectrumAnalyzer.h・tools/test_eq（`bash tools/test_eq/run.sh` ALL OK）を追加。MSN030Unmasking に vendor 済み。
- 2026-12-17 追記（MSN040 段階1）：0.1.6 に Compressor.h・DynMeter.h・tools/test_dyn を追加。`bash tools/test_dyn/run.sh` で T1 素通し・T2 comp::Core と同一・T3 Webノートと同一（6e-7 dB）・T4 サンプルレート・T6 単調性が通ることを確認（Linux で実行。Mac では未実行）。ビルド（JUCE）・DAW は未確認。
- 2026-12-16 記録整合（読み取り確認：git log/Releases）：jpk-lab-core 0.1.5（MyMix：My Mix/Lessons 切替・共有設定・ガイドライト）は d84d8fd で main にコミット・push 済み。バージョンは VERSION ファイルで管理（CMakeLists.txt は無い）。MSN010/020/025/060/065 がこれを同期して使用。下の「未設定」「2026-12-12」の記述は古い。
- 最終更新：2026-12-12（引き継ぎキット初期導入）
- バージョン（CMakeLists.txt）：未設定（要確認）
- ビルド・auval・実機確認：要確認（直近の状態は下の自動スナップショットを参照）
- いま取り組んでいること：（次の作業開始時に記入）
- 済んだこと（直近）：引き継ぎキット（SPEC / HANDOFF / DECISIONS / 全AI共通ルール）導入
- 次にやること：（次のタスクを記入）
- ハマっている点・注意：Windows版は実機未検証。GitHub push・リリースは最終確認後のみ。

## 作業ログ（自動スナップショット・直近3件保持）
<!-- handoff.sh とライフサイクルフックがここを自動更新する。手で消さない。 -->
<!-- AUTO-SNAPSHOT-START -->
### スナップショット 2026-12-12 13:46
- CMake VERSION: `（CMakeLists.txt なし）`
- Git管理: なし（直近更新ファイル上位5件）:
  - `src/ScalingEditor.h`
  - `src/StemSynth.h`
  - `src/MeterDSP.h`
<!-- AUTO-SNAPSHOT-END -->

- 2026-12-18: MSN090 Bus は新規 core なし（Compressor/DynMeter/EqCore を再利用）。core は 0.1.16 のまま。

- 2026-12-18 追記: VERSION 0.1.17。JpkTokens.h / JpkFlat.h（FlatButton・ArcKnob・LessonPicker・縦メーター・フラット針VU・CreditLabel・FlatLookAndFeel）追加、MSN090Bus で試用。フォント（Inter/Plex Mono）は未同梱で Hiragino Sans / Menlo 代用。
