# jpk-lab-core（非公開・正本）

MIX練習系 Lab（Mix Balance Lab、Cleanup Lab、今後の Pan & Width Lab など）が共有するコード。
製品へは `tools/vendor.sh <製品フォルダ>` で `ThirdParty/jpk-lab-core/src` にコピーし、製品側では直接編集しない（jpk-reverb-core と同じ方式。公開リポジトリ単体でビルドできる）。

| ファイル | 中身 | 出どころ |
|---|---|---|
| MeterDSP.h | K特性、True Peak、VU（IEC ballistics）、300ms RMS、ラウドネス用ブロック、チャンネルプローブ | Mix Balance Lab 0.1.0 |
| Meters.h | MeterBank：3系統（例 Clean/Dirty/処理後）の Peak・RMS・VU・LUFS-M/S/I・<40Hz・14kHz< | Cleanup Lab 0.1.5 |
| LevelMatch.h | 音量をそろえた A/B（K特性・3秒窓で B を A のラウドネスに合わせる、±18dB） | 新規 |
| SampleSource.h | 練習素材の WAV/AIFF/FLAC ループ再生（~/Music/JPK Lab Samples、メッセージスレッドで読み込み、任意で RMS 正規化） | 新規（0.1.1 で正規化を追加） |
| ResonanceSuppressor.h | レゾナンスサプレッサー（STFT N=2048、Web reso-lab の RSCore/RSStream を移植、ステレオリンク、固定レイテンシー N） | 新規（0.1.2） |
| StereoMeter.h | 相関計：相関・L/R バランス・幅（S/M）・モノ化時の低下（K特性）・パン位置（−3dB則の逆関数） | 新規（0.1.3） |
| LabMission.h | ミッション枠組み：Text（日英）・難易度と許容倍率・結果採点（Criterion/ScoreResult）・3段ヒント・進捗（合格／ヒント数） | 新規（0.1.3、Cleanup Lab から一般化） |
| MyMix.h | 「自分の曲」モード共通：Mode（自分の曲／練習）と起動時の既定、ガイドランプ（Lamp・GuideItem）、トラックの役割（Role）、練習中に道具の値を退避するスナップショット（MyMixSnapshot） | 新規（0.1.5） |
| StemSynth.h | 内蔵デモ素材（4ステム×5パターンの合成ループ） | Mix Balance Lab 0.1.0 |
| Compressor.h | コンプ本体 jpk::dyn::Core（CompAnatomyLab2 の comp::Core と同じ計算。Ratio 1:1・Makeup 0 などは入力をそのまま通す＝ビット一致） | 新規（0.1.6） |
| LabLookAndFeel.h | Lab シリーズの配色・フォント・ノブ/ボタン/コンボの見た目（Pan & Width / Cleanup からの複製） | 新規（0.1.8） |
| LabTexture.h | パネル質感（粉体塗装の微粒子＋水平ヘアライン、256pxタイルを生成。パネル地にのみ重ねる）と四隅のネジ | 新規（0.1.9） |
| DynMeter.h | 直近6秒の GR（95%点）・RANGE・圧縮している時間、拍の位置が分かる素材での「頭の通り」「戻り」（JUCE 不要） | 新規（0.1.6） |
| ScalingEditor.h | ウィンドウ全体の表示倍率（メニュー＋リサイズ） | Mix Balance Lab 0.1.0 |

## 使う製品
- MSN040 Dynamics（0.1.0〜、core 0.1.6〜）
- Cleanup Lab（0.1.6〜）、Mix Balance Lab（0.1.1〜）、Pan & Width Lab（0.1.0〜、core 0.1.3）
- 既存の Cleanup／Mix Balance は 0.1.2／0.1.1 のまま（0.1.3 は新規ファイルの追加だけなので、同期しなくても動作は同じ）

## ルール
- 音・計測値が変わる変更は、製品側でオプション（既定はオフ）にしてから入れる。
- `tools/check.sh <製品>...` で製品側のコピーが正本と同じか確認する。
- 変更したら VERSION を +0.0.1。
- テスト：`tools/test_dyn/run.sh`（Compressor.h・DynMeter.h。CompAnatomyLab2_dev の CompCore.h を基準に読む）。

---
Copyright (c) Johan Plus Kei, Kazufumi Nishida
