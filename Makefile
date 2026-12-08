default:
	LUA_LINK=static
	g++ src/main.cpp src/loaders.cpp src/miniaudio.cpp -I/usr/include/lua5.4 -Wl,-Bstatic -llua5.4 -Wl,-Bdynamic -lglfw -lepoxy -ldl -lpthread -lm -o Tuxtris

debug:
	LUA_LINK=static
	g++ -g -O0 src/main.cpp src/loaders.cpp src/miniaudio.cpp -I/usr/include/lua5.4 -Wl,-Bstatic -llua5.4 -Wl,-Bdynamic -lglfw -lepoxy -ldl -lpthread -lm -o Tuxtris

font:
	python3 src/image_preprocessor.py ./assets/font.png ./assets/processed/font.bin

release:
	mkdir release
	g++ src/main.cpp src/loaders.cpp src/miniaudio.cpp -I/usr/include/lua5.4 -Wl,-Bstatic -llua5.4 -Wl,-Bdynamic -lglfw -lepoxy -ldl -lpthread -lm -o release/Tuxtris
	cp settings.lua release/settings.lua
	cp -r assets release/assets
	cp -r shaders release/shaders
	cp block.glsl release/block.glsl
	zip -r release.zip release/
	rm -r release

