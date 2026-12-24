# both
```bash
mkdir -p deps
cmake -P cmake/opencv.cmake
cmake --preset default #first time
cmake --build --preset default #rebuild subsequent
```

# macbook
```bash
./build/app
./build/app test.mp4 #displays given file into rerun
./build/app --headless test.mp4 #run with no Rerun overhead; for benchmarking
./build/app --save demo.rrd #record then ctrl+c to save as .rrd; can upload rrd into rerun
./build/app --save demo.rrd test.mp4 #record given file into rrd; auto-stops at end of vid
```

# window
```bash
.\build\app.exe
# takes same flags as mac
```
