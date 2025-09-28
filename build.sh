BUILD="./bin"
BIN="path_tracer"

rm -rf $BUILD
mkdir $BUILD

gcc src/main.c -o "$BUILD/$BIN" -lm -std=c11 -O2

