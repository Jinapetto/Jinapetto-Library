# QCfium (高速化 pragma + 高速入出力)
ファイルの先頭 (template より前) に丸ごと貼る。`FastIO` のグローバル変数で `main` の開始前に `cin` が高速化される。

## 注意
- `avx2` で CE / RE になる環境では `avx` にするか消す。`sync_with_stdio(false)` 後は `printf`/`scanf` と混ぜない。
