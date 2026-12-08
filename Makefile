
default:
	python3 src/image_preprocessor.py ./assets/font.png ./assets/processed/font.bin
	g++ -g -O0 src/main.cpp src/loaders.cpp src/miniaudio.cpp -lglfw -lepoxy -ldl -lpthread -lm -o -llua5.4 out/main
code:
	g++ -g -O0 src/main.cpp src/loaders.cpp src/miniaudio.cpp -lglfw -lepoxy -ldl -lpthread -lm -I/usr/include/lua5.4 -llua5.4 -o  out/main
