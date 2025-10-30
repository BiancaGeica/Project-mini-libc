// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */
	void *pointer = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	//NULL = nu am neaparat o adresa unde vreau memorie,
	//primesc random, pot pune si adresa unde vreau memorie in loc
	//size = cata memorie vreau
	//PROT_READ = vreau sa citesc din memorie,
	// PROT_WRITE = vreau sa citesc din memorie,
	//| (sau) = le fac pe ambele (permisiuni)
	//ANONYMOUS = poate avea spatiul nealocat
	//PRIVATE = spatiul alocat unui proces nu este vizibil altui proces
	// -1 = file descriptor, este -1 pt ca am pus MAP_ANONYMOUS
	//0 = pozitia initiala este 0

	//aici se aloca propriu-zis, dar inca nu e salvat

	if (pointer == MAP_FAILED){
		return NULL;
	}

    mem_list_add(pointer, size); //nu dadeau testele pana nu am observat
	                             // biblioteca <internal/mm/mem_list.h> si am adaugat asta
	//practic functia este folosita pentru a salva

    return pointer;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */
	size_t dimensiune_totala = nmemb * size;

    if (nmemb != 0 && dimensiune_totala/nmemb != size){ //verificam sa nu depaseasca dimeniunea alocata
		return NULL;
	}

	void *pointer = malloc(dimensiune_totala); //ii dam spatiu

	if (pointer == NULL){
		return NULL;
	}

    memset(pointer, 0, dimensiune_totala); //punem in spatiul dat null ca la calloc trebuie sa fie initializat

	return pointer;
}

void free(void *ptr)
{
	/* TODO: Implement free(). */
	if (ptr == NULL){
		return;
	}

	struct mem_list *nod_lista = mem_list_find(ptr);
    if (nod_lista == NULL){
		return;
	}

	int lungime_nod = nod_lista->len;

	munmap(ptr, lungime_nod);

	mem_list_del(ptr);
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */
    if (ptr == NULL){
		return malloc(size);
	}

	if(size == 0){
		free(ptr);
		return NULL;
	}

    struct mem_list *nod_lista = mem_list_find(ptr);
    if (nod_lista == NULL){
		return NULL;
	}

	//int lungime_nod = nod_lista->len;
	void *pointer_nou = malloc(size);
	if(pointer_nou == NULL){
		return NULL;
	}

	memcpy(ptr, pointer_nou, size);

	free(ptr);

	return pointer_nou;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */

	int dimensiune = nmemb * size;
	if(nmemb != 0 && dimensiune/nmemb != size){
		return NULL;
	}

	realloc(ptr, dimensiune);

	return ptr;
}
