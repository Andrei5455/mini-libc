// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size)
{
	void *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	if (ptr == MAP_FAILED)
		return NULL;
	mem_list_add(ptr, size);
	return ptr;
}

void *calloc(size_t nmemb, size_t size)
{
	void *ptr = mmap(NULL, size * nmemb, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	if (ptr == MAP_FAILED)
		return NULL;
	mem_list_add(ptr, size * nmemb);
	memset(ptr, 0, size);
	return ptr;
}

void free(void *ptr)
{
	if(!ptr)
		return;
	struct mem_list *ptr_cpy = mem_list_find(ptr);
	if (!ptr_cpy)
		return;
	int ret_val = munmap(ptr_cpy->start, ptr_cpy->len);
	if (ret_val < 0)
		return;
	mem_list_del(ptr_cpy->start);
}

void *realloc(void *ptr, size_t size)
{
	if (!ptr) {
		void *new_ptr = malloc(size);
		mem_list_add(ptr, size);
		return new_ptr;
	} else if (size == 0) {
		free(ptr);
		return NULL;
	}
	struct mem_list *ptr1;
	ptr1 = mem_list_find(ptr);
	if (!ptr1)
		return NULL;
	void *new_ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	if (new_ptr == MAP_FAILED)
		return NULL;
	memcpy(new_ptr, ptr, MIN(ptr1->len, size));
	munmap(ptr1->start, ptr1->len);
	mem_list_add(new_ptr, size);
	return new_ptr;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	return realloc(ptr, nmemb * size);
}
