#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#define VEC_INIT_SIZE	16

#ifndef REALLOC
	#define REALLOC			realloc
#endif

#ifndef FREE
	#define FREE			free
#endif

#ifndef MEMMOVE
	#define MEMMOVE			memmove
#endif

/**
 * for vec(T) 
 * e -> T*
 * */
#define vec_foreach(e,v,i) \
	if((v)->len>0)\
	for(size_t i=0;\
			(i) < (v)->len && (((e) = &(v)->data[(i)]), 1);\
			i++)

#define empty_vec {.cap=0,.len=0,.data=NULL}

#define vec(T) struct {\
	size_t cap;\
	size_t len;\
	T* data;\
}
typedef int (*compareFunc)(const void*,const void*);

#define vec_unpack(V) (void**)&(V)->data,&(V)->len,&(V)->cap,vec_elem_size(V)

#define vec_empty {.data=NULL,.len=0,.cap=0}
#define vec_init(V) Vector_Init_(vec_unpack(V))

#define vec_elem_size(V)	(sizeof((V)->data[0]))

#define vec_reserve(V,n) Vector_Reserve_(vec_unpack(V),n)
#define vec_resize(V,n) Vector_Resize_(vec_unpack(V),n)
#define vec_truncate(V,n) Vector_Truncate_(vec_unpack(V),n)
#define vec_compact(V) Vector_Compact_(vec_unpack(V))
#define vec_expand(V) Vector_Expand_(vec_unpack(V))


#define vec_append(V,val) \
	(\
	 vec_expand(V),\
	 (V)->data[(V)->len++]=val\
	)

#define vec_append_arr(V,arr,len) Vector_AppendArr_(vec_unpack(V),arr,len)
#define vec_append_vec(V1,V2) Vector_AppendArr_(vec_unpack(V1),(V2)->data,(V2)->len)
#define vec_pop(V) (V)->data[--(V)->len]
#define vec_splice(V,start,end) Vector_Splice_(vec_unpack(V),start,end)

#define vec_sort(V,F) qsort((V)->data,(V)->len,vec_elem_size(V),F)
#define vec_find(V,val,F) Vector_Find_(vec_unpack(V),val,F)

#define vec_first(V) (V)->data[0]
#define vec_last(V) (V)->data[(V)->len-1]

typedef vec(void*) vec_void_t;
typedef vec(char) vec_str_t;
typedef vec(int) vec_int_t;
typedef vec(char) vec_char_t;
typedef vec(short) vec_short_t;
typedef vec(long) vec_long_t;
typedef vec(float) vec_float_t;
typedef vec(double) vec_double_t;

void Vector_Init_(void** data,size_t* len,size_t* cap,size_t stride);
void Vector_Free_(void** data,size_t* len,size_t* cap,size_t stride);
void Vector_Resize_(void** data,size_t* len,size_t* cap,size_t stride,size_t newCap);
void Vector_Compact_(void** data,size_t* len,size_t* cap,size_t stride);
void Vector_Reserve_(void** data,size_t* len,size_t* cap,size_t stride,size_t newCap);
void Vector_Truncate_(void** data,size_t* len,size_t* cap,size_t stride,size_t newLen);
void Vector_Splice_(void** data,size_t* len,size_t* cap,size_t stride,size_t start,size_t n);
int Vector_Find_(void** data,size_t* len,size_t* cap,size_t stride,void* val,compareFunc func);
void Vector_Expand_(void** data,size_t* len,size_t* cap,size_t stride);
void* Vector_Append_(void** data,size_t* len,size_t* cap,size_t stride,void* val);
void* Vector_AppendArr_(void** data,size_t* len,size_t* cap,size_t stride,void* arr,size_t arrlen);
