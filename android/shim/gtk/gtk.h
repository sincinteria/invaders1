/* Zamiennik GTK dla Androida: tylko to, czego używają emu*.c/h */
#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
typedef struct _GdkPixbuf GdkPixbuf;
enum { GDK_KEY_space=' ', GDK_KEY_comma=',', GDK_KEY_period='.', GDK_KEY_slash='/',
  GDK_KEY_less='<', GDK_KEY_greater='>', GDK_KEY_question='?', GDK_KEY_1='1', GDK_KEY_2='2',
  GDK_KEY_C='C', GDK_KEY_I='I', GDK_KEY_X='X', GDK_KEY_Z='Z', GDK_KEY_c='c', GDK_KEY_i='i',
  GDK_KEY_x='x', GDK_KEY_z='z', GDK_KEY_Left=0xff51, GDK_KEY_Right=0xff53 };
