
./build.sh
[ "$?" != "0" ] && exit 1

./build-debug.sh
[ "$?" != "0" ] && exit 1

exit 0