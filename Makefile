CFLAGS=-O3 -g
LDFLAGS=

TARGET=test mandel

all: $(TARGET)

# Création de la librairie partagée libppm.so
libppm.so: ppm.c
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@

# Compilation du programme de test
test: main.c libppm.so
	$(CC) $(CFLAGS) $< -L. -lppm -o $@

# Compilation du programme mandel avec linking mathématique et rpath pour libppm.so
mandel: mandel.c libppm.so
	$(CC) $(CFLAGS) $< -L. -lppm -lm -Wl,-rpath=. -o $@

# Nettoyage des fichiers compilés
clean:
	rm -fr $(TARGET) *.so

