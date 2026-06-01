NAME = Busya3D
LIBSLINUX = -lm -lSDL3 -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi -lktx 
LIBSWIN = -lSDL3 -mwindows -lvulkan-1 -lktx
FLAGS = -O2 -ffreestanding -Wall -Wextra  
INCLUDE = -I"src/include"

linux:
	gcc ./src/*.c -o ./bin/$(NAME) $(FLAGS) $(LIBSLINUX) $(INCLUDE)
	cd ./bin; ./$(NAME)

runlinux: 
	cd ./bin; ./$(NAME)

win:
	gcc.exe ./src/*.c -o ./bin/$(NAME) $(FLAGS) $(INCLUDE) $(LIBSWIN)
	cd ./bin; ./$(NAME)

runwin:
	cd ./bin; ./$(NAME)

shaders:
	glslc ./src/shaders/Screen.vert -o ./bin/content/shaders/Screen.spv
	glslc ./src/shaders/Game.frag -o ./bin/content/shaders/Game.spv

textures:
	toktx bin/content/mahbase.ktx2 src/textures/mahbase.png
	toktx bin/content/grass.ktx2 src/textures/grass.png
	toktx bin/content/snow.ktx2 src/textures/snow.png
	toktx bin/content/sand.ktx2 src/textures/sand.png
	toktx bin/content/leaves.ktx2 src/textures/leaves.png
	toktx bin/content/oak.ktx2 src/textures/oak.png
	toktx bin/content/birch.ktx2 src/textures/birch.png
	toktx bin/content/wood1.ktx2 src/textures/wood1.png
	toktx bin/content/wood2.ktx2 src/textures/wood2.png
	toktx bin/content/wood3.ktx2 src/textures/wood3.png
	toktx bin/content/art1.ktx2 src/textures/art1.png
	toktx bin/content/art2.ktx2 src/textures/art2.png
	toktx bin/content/cube.ktx2 src/textures/cube.png
	toktx bin/content/plate.ktx2 src/textures/plate.png
	toktx bin/content/floor.ktx2 src/textures/floor.png
	toktx bin/content/sandstone.ktx2 src/textures/sandstone.png
	toktx bin/content/cobblestone.ktx2 src/textures/cobblestone.png
	toktx bin/content/wool.ktx2 src/textures/wool.png
	toktx bin/content/junk.ktx2 src/textures/junk.png
	toktx bin/content/dangerous.ktx2 src/textures/dangerous.png
	toktx bin/content/bricks.ktx2 src/textures/bricks.png
	toktx bin/content/x.ktx2 src/textures/x.png
	toktx bin/content/y.ktx2 src/textures/y.png
	toktx bin/content/z.ktx2 src/textures/z.png
	toktx bin/content/rx.ktx2 src/textures/rx.png
	toktx bin/content/ry.ktx2 src/textures/ry.png
	toktx bin/content/rz.ktx2 src/textures/rz.png
	toktx bin/content/zbuty.ktx2 src/textures/ii.png
	toktx bin/content/sizex.ktx2 src/textures/sizex.png
	toktx bin/content/sizey.ktx2 src/textures/sizey.png
	toktx bin/content/sizez.ktx2 src/textures/sizez.png

dirs:
	mkdir -p bin/content/
	mkdir -p bin/content/shaders
	mkdir deps

clear:
	rm -rf bin deps 
