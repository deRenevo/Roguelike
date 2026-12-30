set -e

mkdir -p bin

echo "Building bin/ClangTidyWrapper..."
g++ -std=c++26 -O3 -march=native -flto -DNDEBUG ClangTidyWrapper.cpp -o bin/ClangTidyWrapper
echo "[OK] Build succeeded: bin/ClangTidyWrapper"
