# both
```bash
mkdir -p deps
cmake -P cmake/opencv.cmake
```

# macbook
```bash
cmake --preset default #first time
cmake --build --preset default && ./build/app
```

# window
```bash
cmake --preset win-local #first time
cmake --build --preset win-local && .\build\app.exe
```
