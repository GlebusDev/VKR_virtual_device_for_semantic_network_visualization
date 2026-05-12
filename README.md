# Виртуальное устройство для визуализации семантических сетей GraphDisplay  
Проект содержит код программного модуля и необходимую для запуска инфраструктуру проекта Millicom (https://github.com/salibek/Millicom/).  

Для запуска следует открыть в среде visual studio файл проекта GraphDisplay.slnx и собрать приложение.  

Для сборки требуется библиотека FLTK, ее можно установить через пакетный менеджер vcpkg.  
Например так:

```
git clone https://github.com/microsoft/vcpkg.git

cd vcpkg

.\bootstrap-vcpkg.bat

.\vcpkg integrate install

.\vcpkg install fltk:x64-windows `
```

Модуль использует утилиты пакета Graphviz ([Ссылка для скачивания](https://graphviz.org/download/)) и конвертер svg изображений resvg ([Ссылка для скачивания](https://github.com/linebender/resvg/releases/download/v0.47.0/resvg-win64.zip)).  
Их следует установить и добавить путь к ним в переменную PATH.


