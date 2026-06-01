#ifndef CONSTRUCTOR_H
#define CONSTRUCTOR_H

#include <stdlib.h>

#undef __P
#define __P(protos) protos

#define STACKED_P			0x01
#define MALLOCED_P			0x02
#define INSTANCE_P			0x04
#define ERROR_p				0x08

struct _a
{
	u_int _st;
	u_char **_m;
	void (*delete_fnc) __P((void*));
};

struct _b
{
	struct _a _m[3];
	u_char *_p0;
	u_char *_p1;
	u_char *_p2;
	void (*delete_p) __P((struct _b*));
	u_char* (*new_p) __P((struct _b*, u_char*, size_t, u_char**));
};

struct _c
{
	struct _a _m[2];
	struct _b *_b0;
	u_char *_p0;
	void (*delete_p) __P((struct _c*));
	u_char* (*new_p) __P((struct _c*, u_char*, size_t, u_char**));
};

static inline void __delete_p_b(struct _b *__b)
{
u_int __i;
struct _a *__p;

	__i = 0;
	do
	{
		__p = &(__b->_m[__i]);
		if(*(__p->_m) && (__p->_st & INSTANCE_P))
		{
			__p->delete_fnc(*(__p->_m));
			__p->_st &= ~INSTANCE_P;
		}
		else if(*(__p->_m) && (__p->_st & MALLOCED_P))
		{
			free(*(__p->_m));
			*(__p->_m) = 0;
			__p->_st &= ~MALLOCED_P;
		}
		else if(*(__p->_m) && (__p->_st & STACKED_P))
		{
			*(__p->_m) = 0;
			__p->_st &= ~STACKED_P;
		}
		else
			__p->_st = 0;
	}
	while(++__i < 3);
}

static inline u_char *__new_p_b(struct _b *__b, u_char *_d, size_t __siz, u_char **_p)
{
u_int __i;
struct _a *__p;

	__i = 0;
	do
	{
		if(*(__b->_m[__i]._m) == *_p)
		{
			__p = &(__b->_m[__i]);
			goto pop;
		}
	}
	while(++__i < 3);

	return 0;
pop:
	__p->_st = 0;
	if(_d)
	{
		*(__p->_m) = _d;
		__p->_st |= STACKED_P;
		return *(__p->_m);
	}
	else if(__siz)
	{
		*(__p->_m) = (u_char*)malloc(__siz);
		if(*(__p->_m))
		{
			__p->_st |= MALLOCED_P;
			return *(__p->_m);
		}
		else
		{
			__p->_st |= ERROR_p;
			return 0;
		}
	}
	else
	{
		__p->_st = 0;
		return 0;
	}
}

static inline struct _b *new_struct_b(void)
{
struct _b *__p;

	__p = (struct _b*)calloc(1, sizeof(struct _b));
	if(__p)
	{
		__p->new_p = __new_p_b;
		__p->delete_p = __delete_p_b;
		*(&(__p->_m[0]._m)) = &(__p->_p0);
		*(&(__p->_m[1]._m)) = &(__p->_p1);
		*(&(__p->_m[2]._m)) = &(__p->_p2);
		return __p;
	}
	else
		return 0;
}

static inline void delete_struct_b(void *_b)
{
struct _b *__p = _b;
	__p->delete_p(__p);
	free(__p);
}

static inline void __delete_p_c(struct _c *__c)
{
u_int __i;
struct _a *__p;

	__i = 0;
	do
	{
		__p = &(__c->_m[__i]);
		if(*(__p->_m) && (__p->_st & INSTANCE_P))
		{
			__p->delete_fnc(*(__p->_m));
			__p->_st &= ~INSTANCE_P;
		}
		else if(*(__p->_m) && (__p->_st & MALLOCED_P))
		{
			free(*(__p->_m));
			*(__p->_m) = 0;
			__p->_st &= ~MALLOCED_P;
		}
		else if(*(__p->_m) && (__p->_st & STACKED_P))
		{
			*(__p->_m) = 0;
			__p->_st &= ~STACKED_P;
		}
		else
			__p->_st = 0;
	}
	while(++__i < 2);
}

static inline u_char *__new_p_c(struct _c *__c, u_char *_d, size_t __siz, u_char **_p)
{
u_int __i;
struct _a *__p;

	__i = 0;
	do
	{
		if(*(__c->_m[__i]._m) == *_p)
		{
			__p = &(__c->_m[__i]);
			goto pop;
		}
	}
	while(++__i < 2);

	return 0;
pop:
	__p->_st = 0;
	if(_d)
	{
		*(__p->_m) = _d;
		__p->_st |= STACKED_P;
		return *(__p->_m);
	}
	else if(__siz)
	{
		*(__p->_m) = (u_char*)malloc(__siz);
		if(*(__p->_m))
		{
			__p->_st |= MALLOCED_P;
			return *(__p->_m);
		}
		else
		{
			__p->_st |= ERROR_p;
			return 0;
		}
	}
	else
	{
		__p->_st = 0;
		return 0;
	}
}

static inline struct _c *new_struct_c(void)
{
struct _c *__p;

	__p = (struct _c*)calloc(1, sizeof(struct _c));
	if(__p)
	{
		__p->new_p = __new_p_c;
		__p->delete_p = __delete_p_c;
		*(&(__p->_m[0]._m)) = &(__p->_p0);
		*(&(__p->_m[1]._m)) = &(__p->_b0);
		__p->_m[1]._st |= INSTANCE_P;
		__p->_m[1].delete_fnc = delete_struct_b;
		__p->_b0 = new_struct_b();
		return __p;
	}
	else
		return 0;
}

static inline void delete_struct_c(void *_c)
{
struct _c *__p = _c;
	__p->delete_p(__p);
	free(__p);
}

#endif /* CONSTRUCTOR_H */
