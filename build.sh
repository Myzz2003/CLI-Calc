cd build
rm bin/*
cmake ..
make -j8
if [ $? -eq 0 ]; then
    echo "Build succeeded. Test:"
    bin/clicalc "1.2+2.1=" -v
else
    echo "Build failed."
fi