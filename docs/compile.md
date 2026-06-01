# КАК СКОМПИЛИРОВАТЬ

## И так если есть дебиан и ты уже установил линукс

1. клонировать репозиторий к себе в любую директорию 

Долбанный гитхаб своей двухфакторкой поломал возможность входа в пользователя через git а это частный репозиторий так что

<img width="1217" height="708" alt="image" src="https://github.com/user-attachments/assets/5be60227-cad7-4ae7-a95e-3632c9d3aaf9" />

2. Зайти в директорию проекта 

~~~
cd BitLoom-Engine
~~~

4. создать папки и файлики для билда

~~~
mkdir -p bin/content/; mkdir -p bin/content/shaders; mkdir -p bin/content/textures; cp ./Credits.txt ./bin/Credits.txt
~~~

3. Установить приколы на персональный компьютер

~~~
bash ./scripts/install-packages-deb.sh
~~~


5. сборка компиляция

- компилируем текстурки

~~~
make ktx
~~~

- компилируем шейдеры

~~~
make shaders
~~~

- и компилируем уже бинарник

~~~
make
~~~

или

~~~
make linux
~~~

чтобы автоматически не запускалась програмка при компиляции

6. как запусььтитьь

~~~
cd bin 
./BitLoom

# если не хочит то chmod +x ./BitLoom чтобы сделать запускаемым затем ./BitLoom для запуска
~~~

## шиндавс

1. Скачать установить программку <a href="https://www.msys2.org/">msys2</a>

2. После установки запусти который MSYS2 UCRT64

2. <a href="https://github.com/MahBase/Decade/archive/refs/heads/main.zip">Скачай репозиторий</a> и распакуй в C:\msys64\home\user\Decade-main чтобы там были файлики а не сама папка проекта еще раз

3. установить приколы на персональнй компьютер

   - вбивай в терминал который msys2 ucrt64

~~~
pacman -S mingw-w64-ucrt-x86_64-gcc make mingw-w64-ucrt-x86_64-sdl3 mingw-w64-ucrt-x86_64-shaderc mingw-w64-ucrt-x86_64-vulkan-devel mingw-w64-ucrt-x86_64-ktx-software
~~~

После этого чтобы нормально отлаживать движок нужно настроить слои валидации

Заходим в regedit по директории Компьютер\HKEY_LOCAL_MACHINE\SOFTWARE\Khronos\Vulkan\ExplicitLayers если таких папок нет там то создать

Затем в этой директории правый клик по пустому полю -> Создать  -> Параметр DWORD (32 бита)

Вписать название: C:\msys64\ucrt64\bin\VkLayer_khronos_validation.json

Вот так это все должно выглядить

<img width="1541" height="829" alt="изображение" src="https://github.com/user-attachments/assets/61776b2b-dbc1-4abf-8c7a-ceecbe566ede" />

а теперь назад в тот терминальчик ................

2. Зайти в директорию проекта 

~~~
cd BitLoom-Engine-main
~~~

4. создать папки для билда

~~~
mkdir -p bin/content/ ; mkdir -p bin/content/shaders ; mkdir deps ; cp ./Credits.txt ./bin/Credits.txt
~~~

5. сборка компиляция

- компилируем текстурки

~~~
make ktx
~~~

- компилируем шейдеры

~~~
make shaders
~~~

- и компилируем уже бинарник

~~~
make win
~~~


6. КАК ЗАПУСЬИСЬ СЯСЬ

екзешник компилируется в папку из проекта bin

Если вылетает ошибка то что SDL3.dll не найден то надо просто скопировать файл C:\msys64\ucrt64\bin\SDL3.dll в каталог с екзешником скомпилированного движка

А если движок просто не запускается без причины то надо закомментировать строчку #define VALIDATION_LAYERS в Decade.c и скомпилировать заново (И если будет публичный релиз бинарников то комментировать эту строчку тоже будет надо)
