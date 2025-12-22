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
	//NULL = I don't necessarily have an address where I want memory,
	//I receive a random one, I can also specify the address where I want memory instead
	//size = how much memory I want
	//PROT_READ = I want to read from memory,
	//PROT_WRITE = I want to write to memory,
	//| (or) = I do both (permissions)
	//ANONYMOUS = the space can be unallocated
	//PRIVATE = the allocated space of one process is not visible to another process
	//-1 = file descriptor, it's -1 because we used MAP_ANONYMOUS
	//0 = the initial position is 0

	//here the allocation actually happens, but it's not saved yet

	if (pointer == MAP_FAILED){
		return NULL;
	}

    mem_list_add(pointer, size); //tests were failing until I discovered
	                             //the <internal/mm/mem_list.h> library and added this
	//this function is essentially used for saving

    return pointer;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */
	size_t dimensiune_totala = nmemb * size;

    if (nmemb != 0 && dimensiune_totala/nmemb != size){ 
		return NULL;
	}

	void *pointer = malloc(dimensiune_totala); //I give it space

	if (pointer == NULL){
		return NULL;
	}

    memset(pointer, 0, dimensiune_totala); //we set the space to null because calloc requires it to be initialized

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
