# VFSCore – Experimental Virtual File System

**VFSCore** は、遊びと実験目的で作った仮想ファイルシステム実装です。  
動作は保証されず、仕様は頻繁に変わる可能性があります。  
興味本位で作ったものなので、実用性はありません。

---

## Status
- 実験的プロジェクト  
- 動作保証なし  
- テスト未完成  
- API/仕様は変更される可能性あり  
- 放置される可能性あり  

---

## Project Structure
- [フォルダ構成](./docs/folder.txt)  
- [依存関係図](./docs/dependncy.txt)

---

## Overview
- **VFSCore**  
  ルート API。Reader/Writer を通して仮想ファイル操作を行う。

- **VFSCoreReader / VFSCoreWriter**  
  抽象クラス。ユーザー定義の Reader/Writer を追加可能。

- **Registry**  
  Reader/Writer の登録・管理。

- **Providers**  
  デフォルト実装（ローカルファイル読み書き）。

- **VFSCoreManager**  
  永続化や設定管理。

- **VFSCoreSetting**  
  ユーザー設定レイヤー。

---

## Tests
`test/vfs/` に簡単なテストがありますが、  
**未完成であり、動作を保証するものではありません。**

---

## Build Notes
C++20 の機能を使用しているため、C++20 以上のコンパイラでビルドしてください。

---

## License
[MIT License](./LICENSE)

---

## Disclaimer
このプロジェクトは個人の趣味で作られたものであり、  
**実用性・安定性・安全性は一切保証されません。**  
動かないことがありますが、その場合はご自身で修正して遊んでください。

---

## AI Usage
このプロジェクトの開発および README の作成には、AI（Microsoft Copilot）による補助を使用しています。  
最終的な判断・編集はすべて作者が行っています。