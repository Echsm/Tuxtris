default:
	g++ src/main.cpp src/loaders.cpp src/miniaudio.cpp -lglfw -lepoxy -ldl -lpthread -lm -I/usr/include/lua5.4 -llua5.4 -o Tuxtris

debug:
	g++ -g -O0 src/main.cpp src/loaders.cpp src/miniaudio.cpp -lglfw -lepoxy -ldl -lpthread -lm -I/usr/include/lua5.4 -llua5.4 -o Tuxtris

font:
	python3 src/image_preprocessor.py ./assets/font.png ./assets/processed/font.bin

release:
	mkdir release
	g++ src/main.cpp src/loaders.cpp src/miniaudio.cpp -lglfw -lepoxy -ldl -lpthread -lm -I/usr/include/lua5.4 -llua5.4 -o release/Tuxtris
	cp settings.lua release/settings.lua
	cp -r assets release/assets
	cp -r shaders release/shaders
	cp block.glsl release/block.glsl
	zip release.zip release/*
	rm -r release

