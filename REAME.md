# FDS-ARK DISKSYSTEM I/F CARTRIDGE

![fds-ark-logo](docs/FDS-ARK_IF_small.svg)

![a1st_fdsark.jpg](docs/pics/a1st_fdsark.jpg)

## 概要

FDS-ARK は、MSX にファミコン ディスクシステム用ドライブ（HVC-022）を接続するためのインターフェースカートリッジです。

ディスクシステムのディスクカードを、MSX-DOS2 の上位互換 OS である **Nextor** から利用可能なストレージメディアとして扱うことができます。

本リポジトリでは、

- ハードウェア設計データ
- ファームウェア
- Nextor 用ドライバ
- 関連ソースコード

を公開しています。

> [!IMPORTANT]
> FDS-ARK は「MSXでディスクシステムのゲームを遊ぶための装置」ではありません。
> ディスクカードを MSX 用ストレージとして利用することを目的としたインターフェースです。

---

# 主な機能

- ディスクシステムドライブ（HVC-022）を MSX に接続
- ディスクカードを FAT12 形式でフォーマット
- ディスクカードへのファイル保存・読み出し
- Nextor v3 対応(v2以前は使用できない)
- 224KB マッパー RAM 搭載
- microSDを Nextor ドライブとして利用可能

---

# このプロジェクトについて

ディスクカード片面の容量は約 54KB しかありません。これは一般的な MSX の 2DD フロッピーディスク（約 640KB）の 1/10 以下であり、実用的なストレージとは言えません。
しかし、

- ディスクシステムドライブの再利用
- ディスクカードへの FAT12 実装
- Nextor 用デバイスドライバ開発
- MSX とディスクシステムの接続実験

といった技術的な題材として面白いと考え、本プロジェクトを公開しています。

---

# 制限事項
FDS-ARK の目的は、ディスクカードを MSX 用ストレージとして利用することです。そのため、

- ファミコンゲームが記録されたディスクカードを読み書きすることはできません
- ゲームディスクのバックアップ用途には対応していません
- ディスクカードは MSX 用にフォーマットして使用します

---

# 使用上の注意
## ディスクカードについて
使用するディスクカードは、MSX 用メディアとして初期化（フォーマット）する必要があります。
初期化すると既存の内容は完全に消去され、元に戻すことはできません。
そのため、

- 読み込みエラーが発生するカード
- ゲームとして利用できなくなったカード

を使用することを推奨します。

## スロットについて
FDS-ARK は拡張スロットでは使用できません。
内部で拡張スロットの仕組みを利用しているため、通常スロットへ装着してください。

## 対応ドライブ
使用できるドライブは以下のいずれかです。

- ディスクシステム前期型ドライブ
- 書き込み対応改造済み後期型ドライブ

未改造の後期型ドライブでは正常に書き込みできません。

## CPU高速動作モードについて
以下の高速動作モードでは正常に動作しません。

- Panasonic FS-A1WX の高速モード
- Panasonic FS-A1FX の高速モード
- Panasonic FS-A1WSX の高速モード
- その他 MSX互換機のオーバークロック動作

MSX turboR の R800 モードでは正常に動作します。

---

# 必要な機材
- MSX本体
- FDS-ARK カートリッジ
- FDS-ARK 接続ケーブル
- ディスクシステムドライブ（HVC-022）
- microSDカード

## ドライブ条件
- 前期型ドライブ
- または書き込み対応改造済み後期型ドライブ

---

# FDS-ARK の製作
## 必要なもの
### 基板
ガーバーデータおよび部品表（BOM）は pcb フォルダ内を参照してください。
- 部品表 [partslist_FDS-ARK-01E](docs/partslist_FDS-ARK-01E.xlsx)
- ガーバーデータ [gerbar_FDS-ARK-01E](gerbar_FDS-ARK-01E.zip)

### ファームウェア
RP2350用には以下のファームウェアを書き込みます
- firmware [fds-ark.uf2](rp2350b/dist/fds-ark.uf2)

### FDS-ARK-01E 組み立て
Pic1. 参考完成写真(表面)
![pics_fds-ark-01e_front](pcb/pics_fds-ark-01e_front.JPG)
参考の完成写真(裏面)↓
Pic2. ![pics_fds-ark-01e_back](pcb/pics_fds-ark-01e_back.JPG)
組み立て時の注意事項は以下を参照してください。
1. J1とJ2を導線でつないでください。Pic.1で中央に見える青い線がそれです。
2. Pic2. の左上に実装しているUSBコネクタ基板（WaveShare Core2350B2-Kit）は、RP2350へのファームウェア書込みにしか使用しませんので、実装は必須ではありません。


---

# FDS-ARK の使い方
## 初回セットアップ
### 1. microSDカードを準備する
Windows PC で microSD カードに 2GB 未満の FAT パーティションを作成します。

### 2. Nextorカーネルを配置する
microSD に以下のフォルダを作成します。

```text
\ct-ark2c
```

その中に

```text
NEXTR3B2.ROM
```

を配置してください。

このファイルは FDS-ARK 専用ドライバを組み込んだ Nextor カーネルです。

FDS-ARK は起動時にこのファイルを読み込みます。

### 3. システムファイルを配置する

microSD のルートに以下を配置します。

```text
NEXTOR.SYS
COMMAND3.COM
```

### 4. SW(S1)は下側にする
- SW(S1)は下側固定にしてください。
- maicroSDカードに、\ct-ark2\ct-ark2.sys ファイルを配置してSWを上側にして起動するとCT-ARK MENUが起動します。CT-ARK MENUの使い方は、[CT-ARK2](https://github.com/cliffgraph/CT-ARK2)を参照してください。

### 5. MSXで動かす

1. FDS-ARK とディスクシステムドライブを接続する
2. microSD を挿入する
3. FDS-ARK を MSX に装着する
4. MSX の電源を投入する

正常に起動すると Nextor 3 が起動します。

---
# Nextor version 3 beta 2 用のドライバのビルド
Nextor3に組み込むディスクシステムディスドライブを動作させるためのデバイスドライバのバイナリは、rp2350b/distfdsdriver.bin/です。ソースコードは、rp2350b/fdsdriver を参照してください。
本ソースコードのビルドは [AILZ80ASM](https://github.com/AILight/AILZ80ASM) を使用しています。

---
# ソースコードについての付記
FDS-ARK のソースコードは、ROMカートリッジエミュレータ **CT-ARK2** をベースに開発されています。
そのためソースコード中には `CT-ARK` や `CT-ARK2` という名称が多数登場します。
詳細については [CT-ARK2リポジトリ](https://github.com/cliffgraph/CT-ARK2)を参照してください。

---
# FDS-ARKが使用しているソフトウェア
- FatFs Copyright (C) 20xx, ChaN, all right reserved. http://elm-chan.org/fsw/ff/00index_e.html
- Nextor version 3 beta 2. (c) 2018 Nestor Soriano Vilchez, https://github.com/Konamiman/Nextor

---
# LICENSEと利用に関する注意事項
1. CT-ARK2のファームウェアとそのソースコード、回路図データおよび資料ファイルは MIT License で配布されます。ただし、CT-ARK2 は、FatFsを使用しています。FatFsのソースコードの扱いに関してはFatFsのLICENSEに従ってください。
2. 本作品は同人ハードウェア＆ソフトウェアです。本作品の設計およびソフトウェアは品質を保証していません。MSX本体やその周辺機器が故障、破損したとしても自身で責任を負える方のみ本作品をご利用ください。特にハードウェアの製作を伴いますのでリスクがあります。製作の腕に自身のある方のみご利用ください。
3. 本作品の設計資料とソースコードの改変や改造、また、別の作品への利用、商用利用は自由です。ただし、1. 2.の制限を超える利用は各自でその責任と義務を負ってください。

---
Copyright (C) 2026, Harumakkin. X(Twitter): @harumakkin
