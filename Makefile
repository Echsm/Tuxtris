default:
	g++ src/main.cpp src/loaders.cpp src/miniaudio.cpp -Iinclude -llua5.4 -lglfw -lepoxy -ldl -lpthread -lm -o Tuxtris

flatpak:
	flatpak-builder --repo=build-repo --force-clean flatpak/build-dir flatpak/io.github.tuxtris.Tuxtris.yml && flatpak build-bundle build-repo Tuxtris.flatpak io.github.tuxtris.Tuxtris

flatpak-internal:
	g++ src/main.cpp src/loaders.cpp src/miniaudio.cpp -DFLATPAK \
	-I/usr/include/lua5.4 -I/app/include -Iinclude \
	-L/app/lib \
	-Wl,-Bstatic -llua -Wl,-Bdynamic \
	-lglfw -lepoxy -ldl -lpthread -lm \
	-o Tuxtris
debug:
	g++ -g -O0 src/loaders.cpp src/miniaudio.cpp -Iinclude -llua5.4 -lglfw -lepoxy -ldl -lpthread -lm -o Tuxtris
font:
	python3 src/image_preprocessor.py ./assets/font.png ./assets/processed/font.bin
zip:
	mkdir release
	g++ src/main.cpp src/loaders.cpp src/miniaudio.cpp -I/usr/include/lua5.4 -Wl,-Bstatic -llua5.4 -Wl,-Bdynamic -lglfw -lepoxy -ldl -lpthread -lm -o release/Tuxtris
	cp settings.lua release/settings.lua
	cp -r assets release/assets
	cp -r shaders release/shaders
	cp block.glsl release/block.glsl
	zip -r Tuxtris.zip release/
	rm -r release
