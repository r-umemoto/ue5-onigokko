# UE5 Onigokko (`ue5-onigokko`)

**AI 駆動ゲーム開発パイプライン（[ue5-ai-pipeline](https://github.com/r-umemoto/ue5-ai-pipeline)）の実証デモ第1号（Unreal Engine 5.6.1 / C++）**

Unreal Editor 上での手作業（レベル配置・BP 構築・アセット手動インポート）を一切行わず、**C++ ロジック・純 C++ HUD・UE 5.6 ヘッドレス Python によるレベル自動生成・ローカル無料 AI による 3D モデル＆2K PBR テクスチャ生成・Headless Blender 自動リギング＆アニメーションベイク** までを一気通貫の CLI で構築した鬼ごっこゲームです。

![UE5 Onigokko 実機プレイデモ（2K PBRテクスチャ＋自動リグ＆骨格アニメーション）](docs/gameplay_demo.gif)

---

## ローカル無料 AI で自動生成・導入した 3D アセット一覧

`Assets/assets_manifest.json` のテキスト定義から、ローカル GPU（`SDXL-Turbo` → `Hunyuan3D-2mini` → `trimesh` 浮遊ゴミ除去＆正規化 → `Hunyuan3D-2 Paint` 2K PBR テクスチャ合成 → `Blender 5.3` ヘッドレス自動リギング＆`Idle`/`Run` ベイク → UE 5.6 ヘッドレス自動インポート）で一括生成しました。

| 鬼 (`char_oni` / 180cm) | 逃走者 (`char_runner` / 170cm) | 木箱 (`prop_obstacle_crate` / 150cm) | 石柱 (`prop_pillar` / 300cm) |
| :---: | :---: | :---: | :---: |
| ![char_oni](Assets/References/char_oni.png) | ![char_runner](Assets/References/char_runner.png) | ![prop_obstacle_crate](Assets/References/prop_obstacle_crate.png) | ![prop_pillar](Assets/References/prop_pillar.png) |

---

## ゲームループ＆状態遷移

```mermaid
stateDiagram-v2
    [*] --> Countdown: ラウンド開始 / Rキー
    Countdown --> Playing: 3秒経過
    Playing --> Caught: 鬼が120cm以内に接触
    Playing --> Escaped: 60秒間逃げ切る
    Caught --> Countdown: Rキーでリスタート
    Escaped --> Countdown: Rキーでリスタート
```

### 主な実装ポイント（すべて C++ / スクリプト生成）
- **プレイヤー（逃走者）**：WASD / 矢印移動 ＋ `Shift` / `Space` ダッシュ（スタミナ消費・自動回復・枯渇クールダウン）
- **鬼 AI**：左右レイキャストによる障害物回避ステアリング ＋ **残り 15 秒でスピードアップ（FINAL RUSH）**
- **自動リグ＆骨格アニメーション連動（`AOnigokkoCharacter`）**：コンストラクタで `USkeletalMesh` と `Idle`/`Run` `UAnimSequence` を事前ロード（Play 開始時のポップインなし）。移動速度に応じて `Idle` ↔ `Run` を自動切替し、ダッシュ／最終ラッシュ時は再生速度（`SetPlayRate`）と前傾姿勢を連動（リグ無しメッシュ時は `StaticMesh`＋プロシージャルモーションへ自動フォールバック）
- **2K PBR テクスチャ＆精密コリジョン**：全 4 アセットへ 2K PBR テクスチャを自動適用（キャラクターは `used_with_skeletal_mesh=True` の専用マテリアル `M_<id>` を自動生成）、木箱・石柱プロップには `ComplexAsSimple` コリジョンを自動設定
- **自動アリーナ生成**：30m × 30m の床・外周壁 4 面・生成済み障害物（木箱×4・石柱×4）を `AOnigokkoGameMode` で動的構築
- **純 C++ HUD（`AOnigokkoHUD`）**：カウントダウン・残り時間・勝敗バナー・スタミナゲージ・操作ガイドを Canvas 直接描画（バイナリ Widget BP 不使用）
- **照明付きレベル自動生成**：`Scripts/create_arena_map.py` により `L_OnigokkoArena.umap`（太陽光・SkyLight・SkyAtmosphere・PlayerStart）をヘッドレス生成

---

## 操作方法

| キー | 操作 |
| :--- | :--- |
| `W` `A` `S` `D` / 矢印キー | 移動 |
| `Shift` / `Space` | ダッシュ（スタミナ消費） |
| `R` | いつでも即リスタート |

---

## 動作環境・依存構成

| 項目 | 要件 / 検証済み構成 |
| :--- | :--- |
| **OS** | Windows 11 (64-bit) |
| **Game Engine** | Unreal Engine 5.6.1 (DirectX 12 / Shader Model 6) |
| **C++ Toolchain** | Visual Studio 2022 / Build Tools 2022 (MSVC 14.38) |
| **UE C++ 依存モジュール** | `Core`, `CoreUObject`, `Engine`, `InputCore`（外部プラグイン依存なし） |
| **UE 有効化プラグイン** | `PythonScriptPlugin`, `EditorScriptingUtilities`（いずれも UE 標準同梱） |
| **ビルド＆アセット生成** | [ue5-ai-pipeline](https://github.com/r-umemoto/ue5-ai-pipeline)（アセット再生成時のみローカル GPU 環境を使用） |

---

## 起動方法

1. 本リポジトリをクローン
2. [ue5-ai-pipeline](https://github.com/r-umemoto/ue5-ai-pipeline) で C++ ビルドを実行：
   ```powershell
   .\ue_pipeline.ps1 build -Project "<path-to>\ue5-onigokko"
   ```
3. `Onigokko.uproject` を Unreal Engine 5.6 で開き、**Play（Alt+P）** を押すと即プレイ可能です。
