// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	//Copies the C string pointed by source into the array pointed by destination, 
	//including the terminating null character (and stopping at that point).
	
	int i = 0;
	
	while(*(source + i) != '\0'){
		*(destination + i) = *(source + i);
		i++;
	}

	*(destination + i) = '\0';

	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	//Copies the first num characters of source to destination.
	//If the end of the source C string (which is signaled by a null-character) is found before 
	//num characters have been copied, destination is padded with zeros until a total of num characters have been written to it.

    int i = 0;

	while(*(source + i) != '\0' && len != 0){
		*(destination + i) = *(source + i);
		i++;
		len--;
	}
 
    /*if(len == 0){
		*(destination + i) = '\0';
	}*/

	while(len){
		*(destination + i) = '\0';
		i++;
		len--;
	}

	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */
	//Appends a copy of the source string to the destination string. 
	//The terminating null character in destination is overwritten by the first character of source, 
	//and a null-character is included at the end of the new string formed by the concatenation of both in destination.

    int i = 0;

	while(*(destination + i) != '\0'){
        i++;
	}

    int j = 0;
	while(*(source + j) != '\0'){
		*(destination + i) = *(source + j);
		j++;
		i++;
	}

	*(destination + i) = '\0';

	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	// Appends the first num characters of source to destination, plus a terminating null-character.
	//If the length of the C string in source is less than num, only the content up to the terminating null-character is copied.

    int i = 0;

	while(*(destination + i) != '\0'){
		i++;
	}

	int j = 0;
	while(*(source + j) != '\0' && len != 0){
		*(destination + i) = *(source + j);
		j++;
		i++;
		len--;
	}

	*(destination + i) = '\0';

	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */
	//Compares the C string str1 to the C string str2.
	//This function starts comparing the first character of each string. 
	//If they are equal to each other, it continues with the following pairs 
	//until the characters differ or until a terminating null-character is reached.

	int i = 0;
	while(*(str1 + i) != '\0' && *(str2 + i) != '\0'){
         if(*(str1 + i) < *(str2 + i)){
			return -1;
		 }
		 else if(*(str1 + i) > *(str2 + i)){
			return 1;
		 }
		 i++;
	}

	if(*(str1 + i) == '\0' && *(str2 + i) == '\0'){
		return 0;
	}
	else if(*(str1 + i) == '\0'){
		return -1;
	}
	else if(*(str2 + i) == '\0'){
		return 1;
	}
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */
	// Compares up to num characters of the C string str1 to those of the C string str2.
    //This function starts comparing the first character of each string. 
	//If they are equal to each other, it continues with the following pairs until the characters differ, 
	//until a terminating null-character is reached, or until len characters match in both strings, whichever happens first.

	int i = 0;
	while(*(str1 + i) != '\0' && *(str2 + i) != '\0' && len != 0){
		if(*(str1 + i) < *(str2 + i)){
			return -1;
		}
		else if(*(str1 + i) > *(str2 + i)){
			return 1;
		 }
		 i++;
		 len--;
	}

	if(len != 0){
        if(*(str1 + i) == '\0' && *(str2 + i) == '\0'){
		    return 0;
	    }
	    else if(*(str1 + i) == '\0'){
		    return -1;
	    }   
	    else if(*(str2 + i) == '\0'){
		    return 1;
	    }
	}

	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */
	//Returns a pointer to the first occurrence of character in the C string str.
    //The terminating null-character is considered part of the C string. 
    //Therefore, it can also be located in order to retrieve a pointer to the end of a string.
    
	int i = 0;

	while(*(str + i) != '\0'){
		if(c == *(str + i)){
          return (str + i);
		}
		i++;
	}

	if(c == NULL){
		return (str + i);
	}

	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */
	//Returns a pointer to the last occurrence of character in the C string str.
	//The terminating null-character is considered part of the C string. 
	//Therefore, it can also be located to retrieve a pointer to the end of a string.

	int i = 0;
	char *ptr = NULL;

    while(*(str + i) != '\0'){
		if((char)c == *(str + i)){
			ptr = (str + i);
		}
		i++;
	}

    if(c == '\0'){
		ptr = (str + i);
	}

	return ptr;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */
	// Returns a pointer to the first occurrence of needle in haystack, or a null pointer if needle is not part of haystack.
    //The matching process does not include the terminating null-characters, but it stops there.

	int i = 0, j = 0;
	char *ptr = NULL;

	if(*(needle + 0) == '\0'){
		return (char *)(haystack + 0);
	}

	while(*(haystack + i) != '\0'){
		ptr = (haystack + i);
		j = 0;
		int k = i;
		while(*(needle + j) != '\0' && *(haystack + k) != '\0'){
			if(*(haystack + k) != *(needle + j)){
               break;
			}
			j++;
			k++;
		}
		if(*(needle + j) == '\0'){
			return ptr;
		}
		i++;
	}

	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */
	//strrstr( ) function returns pointer to the last occurrence of the string in a given string. 

    int i = 0, j = 0;
	char *ptr = NULL;
	char *final_ptr = NULL;

	if(*(needle + 0) == '\0'){
		return (char *)(haystack + 0);
	}

	while(*(haystack + i) != '\0'){
		ptr = (haystack + i);
		j = 0;
		int k = i;
		while(*(needle + j) != '\0' && *(haystack + k) != '\0'){
			if(*(haystack + k) != *(needle + j)){
               break;
			}
			j++;
			k++;
		}
		if(*(needle + j) == '\0'){
			final_ptr = ptr;
		}
		i++;
	}

	return final_ptr;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */
	//Copies the values of num bytes from the location pointed to by source directly to the memory block pointed to by destination.
    //The underlying type of the objects pointed to by both the source and destination pointers are irrelevant for this function; 
	//The result is a binary copy of the data.
	//The function does not check for any terminating null character in source - it always copies exactly num bytes.

    unsigned char *destination_thing = (unsigned char*) destination;
	unsigned char *source_thing = (unsigned char*) source;

    size_t i = 0;

    while(i < num){
		
		*(destination_thing + i) = *(source_thing + i);
		i++;
	}

	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */
	//Copies the values of num bytes from the location pointed by source to the memory block pointed by destination.
	//Copying takes place as if an intermediate buffer were used, allowing the destination and source to overlap.
	//The function does not check for any terminating null character in source - it always copies exactly num bytes.
	//The underlying type of the objects pointed by both the source and destination pointers are irrelevant for this function; 
	//The result is a binary copy of the data.
	
	unsigned char *destination_thing = (unsigned char*) destination;
    const unsigned char *source_thing = (const unsigned char*) source;

	if(destination_thing == source_thing || num == 0){
		return destination;
	}

	if(source_thing < destination_thing && destination_thing < source_thing + num){
		
		size_t i = num;
		while(i > 0){
           *(destination_thing + (i - 1)) = *(source_thing + (i - 1));
		   i--;
		}
	}else{
		size_t i = 0;
		while(i < num){
           *(destination_thing + i) = *(source_thing + i);
		   i++;
		}
	}

    return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */
	//Compares the first num bytes of the block of memory pointed by ptr1 to the first num bytes pointed by ptr2, 
	//returning zero if they all match or a value different from zero representing which is greater if they do not.

    unsigned char *ptr1_thing = (unsigned char*) ptr1;
	unsigned char *ptr2_thing = (unsigned char*) ptr2;

	size_t i = 0;
	while(i < num){
		if(*(ptr1_thing + i) < *(ptr2_thing + i)){
			return -1;
		}
		else if(*(ptr1_thing + i) > *(ptr2_thing + i)){
			return 1;
		 }
		 i++;
	}

	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */
	//Sets the first num bytes of the block of memory pointed by ptr to the specified value (interpreted as an unsigned char).
	unsigned char *ptr_source = (unsigned char*)source;

	size_t i = 0;
	while(i < num){
		*(ptr_source + i) = value;
		i++;
	}
	return source;
}
