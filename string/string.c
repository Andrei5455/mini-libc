// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	int index = 0;
	while (*(source + index) != '\0') {
		*(destination + index) = *(source + index);
		index++;
	}
	*(destination + index) = '\0';
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	size_t i = 0;
	int zeros = 0;
	for (i = 0; i < len; i ++)
		if (*(source + i) == '\0' || zeros == 1) {
			*(destination + i) = '\0';
			zeros = 1;
		} else {
			*(destination + i) = *(source + i);
		}
	return destination;
}

char *strcat(char *destination, const char *source)
{
	int dest_len = strlen(destination), src_len = strlen(source);
	int index = 0;
	while (index <= src_len) {
		*(destination + dest_len + index) = *(source + index);
		index++;
	}
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	size_t src_len = strlen(source), dest_len = strlen(destination);
	if (src_len < len)
		len = src_len;
	size_t index = 0;
	while (index < len) {
		*(destination + dest_len + index) = *(source + index);
		index++;
	}
	*(destination + dest_len + index) = '\0';
	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	int i = 0;
	while (*(str1 + i) && *(str2 + i) && (unsigned char)*(str1 + i) == (unsigned char)*(str2 + i))
		i++;
	return (unsigned char)*(str1 + i) - (unsigned char)*(str2 + i);
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	if (len == 0)
		return 0;
	size_t i = 0;
	while (i < len && *(str1 + i) && *(str2 + i) && *(str1 + i) == *(str2 + i))
		i++;
	if (i == len)
		return 0;
	return (unsigned char)*(str1 + i) - (unsigned char)*(str2 + i);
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
	for (size_t i = 0; *(str + i) != '\0'; i++)
		if (*(str + i) == c)
			return (char *)(str + i);
	return NULL;
}

char *strrchr(const char *str, int c)
{
	const char *last_occ = NULL;
	for (size_t i = 0; *(str + i) != '\0'; i++)
		if (*(str + i) == c)
			last_occ = str + i;
	if (last_occ != NULL)
		return (char *)last_occ;
	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	if (*needle == '\0')
		return (char *)haystack;
	int needle_len = strlen(needle);
	for (int i = 0; *(haystack + i) != '\0'; i++)
		if (*(haystack + i) == *needle) {
			int index = 0;
			for (int j = i; *(haystack + j) != '\0' && index < needle_len; j++) {
				if (*(haystack + j) != *(needle + index))
					break;
				index++;
			}
			if (index == needle_len)
				return (char *)haystack + i;
		}
	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	if (*needle == '\0')
		return (char *)haystack;
	int needle_len = strlen(needle), last_pos = -1;
	for (int i = 0; *(haystack + i) != '\0'; i++)
		if (*(haystack + i) == *needle) {
			int index = 0;
			for (int j = i; *(haystack + j) != '\0' && index < needle_len; j++) {
				if (*(haystack + j) != *(needle + index))
					break;
				index++;
			}
			if (index == needle_len)
				last_pos = i;
		}
	if (last_pos != -1)
		return (char *)(haystack + last_pos);
	return NULL;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	char *dest = destination;
	const char *src = source;
	for (size_t i = 0; i < num; i++)
		*(dest + i) = *(src + i);
	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	char *dest = destination;
	const char *src = source;
	if (num == 0 || dest == src)
		return destination;
	if (src > dest) {
		for (size_t i = 0; i < num; i++)
			*(dest + i) = *(src + i);
	} else {
		for (size_t i = num; i > 0; i--)
			*(dest + i - 1) = *(src + i - 1);
	}
	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	if (num == 0)
		return 0;
	const unsigned char *ptr1_1 = ptr1;
	const unsigned char *ptr2_1 = ptr2;
	for (size_t i = 0; i < num; i++)
		if (*(ptr1_1 + i) != *(ptr2_1 + i))
			return (int)*(ptr1_1 + i) - (int)*(ptr2_1 + i);
	return 0;
}

void *memset(void *source, int value, size_t num)
{
	char *src = source;
	unsigned int c = (unsigned char)value;
	for (size_t i = 0; i < num; i++)
		*(src + i) = c;
	return source;
}
