*This project has been created as part of the 42 curriculum by hyamaoka.*

# 42-cub3d

**Grade: 125/100** (mandatory part and all bonuses)

## Description

cub3D renders a first-person 3D view of a maze, in the style of Wolfenstein 3D, using raycasting and the MiniLibX graphics library. The map, wall textures and colors are read from a `.cub` scene file.

## Features

**Mandatory**

- Raycasting with the DDA algorithm, with a different texture for walls facing north, south, east and west
- Floor and ceiling colors
- Parsing and validation of `.cub` files (the map must be closed by walls; errors print `Error` and a message)
- Movement with `W` `A` `S` `D`, rotation with `←` `→`, quit with `ESC` or the window's close button

**Bonus**

- Wall collisions
- Minimap
- Doors that open and close with `E`
- Animated sprites
- Mouse rotation (toggle with `R`)

## Instructions

Linux only. Requires the X11 development headers:

```sh
sudo apt install libx11-dev libxext-dev
make
./cub3D assets/maps/valid/test_valid_24_zigzag.cub
```

Test maps are in `assets/maps/valid/` and `assets/maps/invalid/`.
[MiniLibX](https://github.com/42Paris/minilibx-linux) is bundled in `minilibx-linux/` under its own license.

## Resources

- [Lode's Computer Graphics Tutorial: Raycasting](https://lodev.org/cgtutor/raycasting.html)
- [MiniLibX documentation (42 Docs)](https://harm-smits.github.io/42docs/libs/minilibx)
- [Digital differential analyzer (Wikipedia)](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm))

---

<details>
<summary>Japanese Translation (Click to expand)</summary>

*このプロジェクトは、42 のカリキュラムの一環として hyamaoka が作成しました。*

# 42-cub3d

**評価：125/100**（必須パートとボーナスをすべて達成）

## 説明

cub3D は、レイキャスティングとグラフィックライブラリ MiniLibX を使い、迷路の中を Wolfenstein 3D 風の一人称視点で描画するプログラムです。マップ、壁のテクスチャ、色は `.cub` ファイルから読み込みます。

## 機能

**必須パート**

- DDA アルゴリズムによるレイキャスティング。北・南・東・西を向いた壁で別々のテクスチャ
- 床と天井の色
- `.cub` ファイルの読み込みと検証（マップは壁で閉じている必要があり、エラー時は `Error` とメッセージを表示）
- `W` `A` `S` `D` で移動、`←` `→` で回転、`ESC` かウィンドウの閉じるボタンで終了

**ボーナス**

- 壁との衝突判定
- ミニマップ
- `E` で開け閉めできるドア
- アニメーションするスプライト
- マウスでの視点回転（`R` で切り替え）

## 使い方

Linux 専用です。X11 の開発用ヘッダーが必要です。

```sh
sudo apt install libx11-dev libxext-dev
make
./cub3D assets/maps/valid/test_valid_24_zigzag.cub
```

テスト用のマップは `assets/maps/valid/` と `assets/maps/invalid/` にあります。
[MiniLibX](https://github.com/42Paris/minilibx-linux) は、そのライセンスのもとで `minilibx-linux/` に同梱しています。

## 参考資料

- [Lode's Computer Graphics Tutorial: Raycasting](https://lodev.org/cgtutor/raycasting.html)
- [MiniLibX のドキュメント（42 Docs）](https://harm-smits.github.io/42docs/libs/minilibx)
- [DDA（Wikipedia）](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm))

</details>
