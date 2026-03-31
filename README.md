# Practica-2-Marcos-Encinas-Lozano-SO-
Practica 2 Marcos Encinas Lozano Sistemas Operativos 1/4/26

# + REQUISITOS
Linux / WSL

g++ (compilador de C++)

Archivo de datos datos_pinza.txt

Permisos de ejecución para compilar y ejecutar el programa

# + ARCHIVOS PRINCIPALES
pinzas.cpp  --  Programa en C++ que lee el archivo de datos, procesa las muestras y genera el archivo de resultados.

datos_pinza.txt  --  Archivo de entrada con 100 muestras (ID, galga, fuerza izquierda, fuerza derecha).

resultados_pinza.txt  --  Archivo generado que contiene las medias, estabilidad, máximos/mínimos y fuerza total.

# + COMO EJECUTAR LA PRACTICA
Compilar el programa:
g++ pinzas.cpp -o pinzas

Ejecutar el programa:
./pinzas

Mostrar archivo con resultados: 
cat resultados_pinza.txt 


# + SALIDA GENERADA
resultados_pinza.txt incluye:

· Medias de galga y fuerzas
· Estabilidad por muestra
· Valores máximos y mínimos
· Fuerza total aplicada (media, mínimo y máximo)
