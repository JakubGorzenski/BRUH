#include "bru.h"

       |\
     <(.;)
~<,;7  //_)~

    TODO:

->  reimplement file listing
->  fix StrCatList() size calculation
->  make -1 default message response, and -2 close;
->  change v2diIsInside() args order ?
->  parallel(func, void* arg)
->  order functions logically
->  cleanup function names
->  link with libc / use asm for faster math
->  add static settings
->  change main() to MainCRTStartup()
->  return flow control to the user ?
->  change type* x; to type *x;

X>  better file system
X>  change key value from frames to ms
X>  make file io async
X>  add file_transfer_remaining()


    IDEAS;

typedef struct { sint id } file;

string* file_load(string* ret, alloc alloc, string name) {
    
}
bool    file_wait(string* file) {
    if(file)
        return !file->buffer;
    else
        return true;    //  not implemented!!!
}

BRUH_MAIN(bruh* b) {
    {
    STATIC(string, file) *file_load(&file, MemGet, StrC("edit.c"));
    while(file_wait(&file)) BRUH_YIELD;
    }

    static string file;
    file_load(&file, MemGet, StrC("edit.c"));
    while(file_wait(&file))
        BRUH_YIELD;
} BRUH_END

//      file_load();
//      file_save();
//      file_append();
//      ile_delete();


/*

file structure:

ROM/    <- cannot list this directory, blame js
    main.wasm
    manual_config.txt
    other_stuff...
saves/
    save1.game
    save2.game
    save3.game
settings.txt
mods/
    mod_a.ld
    mod_b.ld
    mod_c.ld

*/
