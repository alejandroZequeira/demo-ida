# ida_demo
Implementación del Algoritmo IDA en C. Versión en que utiliza el sistema de archivos y la versión que usa la memoria (IPC)

Esta aplicación divide el arhivo en 5 piezas (chunks) y agrega redundancia, de esta manera con recuperar 3 de las 5 piezas es posible recuperar el archivo original.
## Depencencias
```
sudo apt-get install build-essentials
```

## Compilar
```
sh Compilar.sh
```
Ignorar los warnings/advertencias, el código fue desarrollado hace años y aunque es compatible con el nuevo compilador este muestra advertencias sobre funciones o variables. Sin embargo, los binarios generados ya fueron probados y funcionan correctamente.
## Ejecutar

### Disco
Esta versión de la aplicación lee, realiza las operaciones y almadena los resultados directamente del sistema de archivos
#### Dispersa (dis)
Para ejecutar el binario *dis* se ejecuta el siguiente comando:
```
./dis input.extension chunk1 chunk2 chunk3 chunk4 chunk5
```
En dónde:
* ./dis: indica la ruta y el nombre del binario a ejecutar
* input.extension: indica el nombre del archivo que se va a usar como entrada. Por ejemplo 10MB.txt o puede ser una ruta absoluta /home/user/ida_demo/10MB.txt
* chunk1: indica el nombre de disperso número 1 de 5 que será usado como salida. Por ejemplo c1 o puede ser una ruta absoluta /home/user/ida_demo/c1
* chunk2: indica el nombre de disperso número 2 de 5 que será usado como salida. Por ejemplo c2 o puede ser una ruta absoluta /home/user/ida_demo/c2
* chunk3: indica el nombre de disperso número 3 de 5 que será usado como salida. Por ejemplo c3 o puede ser una ruta absoluta /home/user/ida_demo/c3
* chunk4: indica el nombre de disperso número 4 de 5 que será usado como salida. Por ejemplo c4 o puede ser una ruta absoluta /home/user/ida_demo/c4
* chunk5: indica el nombre de disperso número 5 de 5 que será usado como salida. Por ejemplo c5 o puede ser una ruta absoluta /home/user/ida_demo/c5

Por ejemplo:
```
./dis 10MB.txt chunk1 chunk2 chunk3 chunk4 chunk5
```

#### Recumera (rec)
Para ejecutar el binario *rec* se ejecuta el siguiente comando:
```
./rec chunk1 chunk3 chunk5 output.extension
```
En dónde:
* ./rec: indica la ruta y el nombre del binario a ejecutar
* chunk1: indica el nombre de alguno de los 5 dispersos. Por ejemplo c1 o puede ser una ruta absoluta /home/user/ida_demo/c1
* chunk3: indica el nombre de alguno de los 5 dispersos (debe ser distinto a los otros dos). Por ejemplo c3 o puede ser una ruta absoluta /home/user/ida_demo/c3
* chunk5: indica el nombre de alguno de los 5 dispersos (debe ser distinto a los otros dos). Por ejemplo c5 o puede ser una ruta absoluta /home/user/ida_demo/c5
* output.extension: indica el nombre del archivo que sera generado como salida. Por ejemplo 10MB_HDD.txt o puede ser una ruta absoluta /home/user/ida_demo/10MB_HDD.txt

por ejemplo:
```
./rec chunk1 chunk3 chunk5 10MB_HDD.txt
```
### Memoria
Esta versión de la aplicación lee los datos del sistem de archivos y los guarda en memoria, realiza las operaciones en memoria y almadena los resultadosen el  sistema de archivos

#### Dispersa (dispersa)
Para ejecutar el binario *dispersa* se ejecuta el siguiente comando:
```
./dispersa input.extension chunk1M chunk2M chunk3M chunk4M chunk5M
```
En dónde:
* ./dispersa: indica la ruta y el nombre del binario a ejecutar
* input.extension: indica el nombre del archivo que se va a usar como entrada. Por ejemplo 10MB.txt o puede ser una ruta absoluta /home/user/ida_demo/10MB.txt
* chunk1M: indica el nombre de disperso número 1 de 5 que será usado como salida. Por ejemplo chunk1M o puede ser una ruta absoluta /home/user/ida_demo/chunk1M
* chunk2M: indica el nombre de disperso número 2 de 5 que será usado como salida. Por ejemplo chunk2M o puede ser una ruta absoluta /home/user/ida_demo/chunk2M
* chunk3M: indica el nombre de disperso número 3 de 5 que será usado como salida. Por ejemplo chunk3M o puede ser una ruta absoluta /home/user/ida_demo/chunk3M
* chunk4M: indica el nombre de disperso número 4 de 5 que será usado como salida. Por ejemplo chunk4M o puede ser una ruta absoluta /home/user/ida_demo/chunk4M
* chunk5M: indica el nombre de disperso número 5 de 5 que será usado como salida. Por ejemplo chunk5M o puede ser una ruta absoluta /home/user/ida_demo/chunk5M

por ejemplo:
```
./dispersa 10MB.txt chunk1M chunk2M chunk3M chunk4M chunk5M
```



#### Recumera (recupera)
Para ejecutar el binario *recupera* se ejecuta el siguiente comando:
```
./recupera chunk1 chunk3 chunk5 output.extension
```
En dónde:
* ./recupera: indica la ruta y el nombre del binario a ejecutar
* chunk1M: indica el nombre de alguno de los 5 dispersos. Por ejemplo chunk1M o puede ser una ruta absoluta /home/user/ida_demo/chunk1M
* chunk3M: indica el nombre de alguno de los 5 dispersos (debe ser distinto a los otros dos). Por ejemplo chunk3M o puede ser una ruta absoluta /home/user/ida_demo/chunk3M
* chunk5M: indica el nombre de alguno de los 5 dispersos (debe ser distinto a los otros dos). Por ejemplo chunk5M o puede ser una ruta absoluta /home/user/ida_demo/chunk5M
* output.extension: indica el nombre del archivo que sera generado como salida. Por ejemplo 10MB_M.txt o puede ser una ruta absoluta /home/user/ida_demo/10MB_M.txt

por ejemplo:
```
./recupera chunk1M chunk3M chunk5M 10MB_M.txt
```
