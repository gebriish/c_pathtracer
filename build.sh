BUILD="./bin"
BIN="path_tracer"

rm -rf $BUILD
mkdir $BUILD

gcc src/main.c -o "$BUILD/$BIN" -std=c11 -lm -O2

