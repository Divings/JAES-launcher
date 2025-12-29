# JAES Launcher (C Wrapper)

## 概要

本プログラムは **JAES (Java Encrypt System)** を起動するための  
**C言語製ランチャー（ラッパー）** です。

rpm 版 JAES において、以下の目的で使用されます。

- Java 実行時の JVM オプションを強制指定
- 実行前の作業ディレクトリ変更対応
- 秘密鍵の存在確認と警告表示
- CLI エントリーポイント（例: /usr/bin/jaes）の提供

本コード単体では暗号化処理は行わず、  
`/opt/JAES/JAES.jar` を実行するための補助プログラムです。

---

## 主な機能

- `java -Xmx1g -jar /opt/JAES/JAES.jar` を exec により直接起動
- `--cwd <dir>` オプションによる作業ディレクトリ変更
- 秘密鍵の存在確認  
  (`~/.config/JAES/key/private.pem`)
- 秘密鍵が存在しない場合の警告表示

---

## 対応環境

- Linux（Oracle Linux / RHEL 系を想定）
- rpm 配布環境
- Java 実行環境（OpenJDK / Oracle JDK）

---

## 使い方

```bash
jaes [options]
```

### オプション

| オプション | 説明 |
|----------|------|
| `--cwd <dir>` | 指定したディレクトリに移動してから JAES を起動 |

---

## ライセンス

本ソフトウェアはプロプライエタリライセンスで提供されます。  
詳細は同梱の `LICENSE` ファイルを参照してください。

本コードは JAES (Java Encrypt System) の公式配布物の一部としてのみ
使用が許可されており、単体での再配布・改変・流用は禁止されています。

## 著作権

© 合同会社Anvelk Innovations  
All rights reserved.
