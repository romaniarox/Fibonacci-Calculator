// src_folder/gtk_workaround.h

// 1. COMPLETELY BLOCK ATK headers to prevent redefinitions
#define __ATK_H__
#define __ATK_OBJECT_FACTORY_H__
#define __ATK_TYPE_MACROS_H__

// 2. Define the missing types that GTK expects from ATK 
// (We provide simple pointers so the code compiles)
typedef struct _AtkObject AtkObject;
typedef struct _AtkObjectFactory AtkObjectFactory;
typedef struct _AtkObjectFactoryClass AtkObjectFactoryClass;
typedef struct _AtkRegistry AtkRegistry;

// 3. Disable the autocleanup macros (pragma errors)
#define G_AUTOPTR_H_DISABLED 1
#define GDK_AUTOCLEANUP_H 1
#define GTK_AUTOCLEANUP_H 1

// 4. Stub out GCC specific attributes
#define __attribute__(x)
#define _Pragma(x)
#define __extension__

// 5. Include GTK
#include <gtk/gtk.h>