BUILD="./bin"
BIN="path_tracer"

rm -rf $BUILD
mkdir $BUILD

clang src/main.c -o "$BUILD/$BIN" -std=c11 -O2 -lm -lX11 -lXrandr

