#include "../src/Vec.h"
#include <stdio.h>

#define TEST_SECTION(desc)\
	do{\
		printf("---- RUNNING TEST -> %s\n",desc);\
	}while(0);
#define ASSERT_TEST(cond,str)\
	do{\
		if(!(cond)){\
			printf("TEST FAILED AT %s.%s()[%d] %s\t%s\n",__FILE__,__FUNCTION__,__LINE__,#cond,str);\
			abort();\
		}\
	}while(0);
#define FORI(n) for(int i=0;i<n;i++)
#define LOGVAL(x) printf("%s = %d\n",#x,x)

int compareInt(const void* v1,const void* v2);

int main(void){
	ASSERT_TEST(1, "")
	{
		TEST_SECTION("SIMPLE INSERT empty_vec");
		vec(int) v=empty_vec;
		FORI(1000){
			vec_append(&v,2*i);
		}
		ASSERT_TEST(v.data[0]==0,"SIMPLE INSERT");
		ASSERT_TEST(v.data[1]==2,"SIMPLE INSERT");
		ASSERT_TEST(v.data[999]==2*999,"SIMPLE INSERT");
		ASSERT_TEST(v.len==1000,"SIMPLE INSERT");
	}
	{
		TEST_SECTION("SIMPLE INSERT vec_init");
		vec(int) v;
		vec_init(&v);
		FORI(1000){
			vec_append(&v,2*i);
		}
		ASSERT_TEST(v.data[0]==0,"SIMPLE INSERT");
		ASSERT_TEST(v.data[1]==2,"SIMPLE INSERT");
		ASSERT_TEST(v.data[999]==2*999,"SIMPLE INSERT");
		ASSERT_TEST(v.len==1000,"SIMPLE INSERT");
	}
	{
		TEST_SECTION("vec_foreach");
		vec(int) v;
		vec_init(&v);
		FORI(1000){
			vec_append(&v,2*i);
		}
		int c=0;
		int *val;
		vec_foreach(val,&v , i)
		{
			ASSERT_TEST(2*i==(size_t)(v.data[i]),"FOREACH");
			ASSERT_TEST(2*i==(size_t)(*val),"FOREACH");
			c++;
		}
		ASSERT_TEST(c==1000,"FOREACH");
	}
	{
		TEST_SECTION("STACK OPS");
		vec(int) v;
		vec_init(&v);
		vec_append(&v,2);
		vec_append(&v,4);
		vec_append(&v,6);
		ASSERT_TEST(v.len==3,"STACK_OPS");
		ASSERT_TEST(vec_pop(&v)==6, "STACK OPS");
		ASSERT_TEST(vec_pop(&v)==4, "STACK OPS");
		ASSERT_TEST(vec_pop(&v)==2, "STACK OPS");
		ASSERT_TEST(v.len==0,"STACK_OPS");
	}
	{
		TEST_SECTION("PUSH ARR");
		vec(int) v=empty_vec;
		// LOGVAL(1);
		// vec_init(&v);
		vec_append(&v,0);
		vec_append(&v,2);
		vec_append(&v,4);

		vec(int) v2;
		vec_init(&v2);
		vec_append(&v2,6);
		vec_append(&v2,8);
		vec_append(&v2,10);
		vec_append_vec(&v,&v2);
		FORI(6){
			ASSERT_TEST(v.data[i]==2*i,"CLEAR");
		}
	}
	{
		TEST_SECTION("FIRST AND LAST");
		vec(int) v;
		vec_init(&v);
		vec_append(&v,2);
		vec_append(&v,4);
		vec_append(&v,6);
		ASSERT_TEST(vec_first(&v)==2,"FIRST AND LAST")
		ASSERT_TEST(vec_last(&v)==6,"FIRST AND LAST")
	}
	{
		TEST_SECTION("TRUNCATE");
		vec(int) v;
		vec_init(&v);
		vec_append(&v,2);
		vec_append(&v,4);
		vec_append(&v,6);
		vec_truncate(&v, 100);
		ASSERT_TEST(vec_last(&v)==6,"TRUNCATE")
		vec_truncate(&v, 3);
		ASSERT_TEST(vec_last(&v)==6,"TRUNCATE")
		vec_truncate(&v, 2);
		ASSERT_TEST(vec_last(&v)==4,"TRUNCATE")
		vec_truncate(&v, 1);
		ASSERT_TEST(vec_last(&v)==2,"TRUNCATE")
		vec_truncate(&v, 0);
		ASSERT_TEST(v.len==0,"TRUNCATE")
	}
	{
		TEST_SECTION("vec_splice");
		vec(int) v;
		vec_init(&v);
		FORI(1000){
			vec_append(&v,2*i);
		}
		vec_splice(&v, 0,10000);
		ASSERT_TEST(vec_first(&v)==0, "vec_splice");
		ASSERT_TEST(vec_last(&v)==1998, "vec_splice");
		vec_splice(&v, 10,10000);
		ASSERT_TEST(vec_first(&v)==20, "vec_splice");
		ASSERT_TEST(vec_last(&v)==1998, "vec_splice");
		vec_splice(&v, 0,980);
		ASSERT_TEST(vec_first(&v)==20, "vec_splice");
		ASSERT_TEST(vec_last(&v)==1978, "vec_splice");
	}
	{
		TEST_SECTION("vec_find");
		vec(int) v=vec_empty;
		vec_append(&v,3);
		vec_append(&v,8);
		vec_append(&v,6);
		vec_append(&v,10);
		vec_append(&v,12);
		int val=3;ASSERT_TEST(vec_find(&v,&val, compareInt)==0,"vec_find");
		val=4;ASSERT_TEST(vec_find(&v,&val, compareInt)==-1,"vec_find");
		val=6;ASSERT_TEST(vec_find(&v,&val, compareInt)==2,"vec_find");
		val=12;ASSERT_TEST(vec_find(&v,&val, compareInt)==4,"vec_find");
		val=13;ASSERT_TEST(vec_find(&v,&val, compareInt)==-1,"vec_find");
	}
	{
		TEST_SECTION("vec_sort");
		vec(int) v=vec_empty;
		vec_append(&v,5);
		vec_append(&v,3);
		vec_append(&v,34);
		vec_append(&v,43);
		vec_append(&v,24);
		vec_append(&v,24);
		vec_append(&v,1);
		//1,3,5,24,24,34,43
		int res[]={1,3,5,24,24,34,43};
		vec_sort(&v,compareInt);
		int i=0;
		FORI(v.len)
			ASSERT_TEST(v.data[i]==res[i],"vec_sort");
	}
	printf("ALL TESTS PASSED\n");
	
	return 0;
}
int compareInt(const void* v1,const void* v2){
	int i1=*(int*)v1;
	int i2=*(int*)v2;
	return i1-i2;
}
