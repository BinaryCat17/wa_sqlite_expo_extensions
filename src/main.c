// Copyright 2024 Roy T. Hashimoto. All Rights Reserved.
#include <emscripten.h>
#include <sqlite3.h>
#include <stdio.h>
#include "../../sqlite_extensions/sqlean/src/uuid/extension.c"
#include "../../sqlite_extensions/sqlean/src/sqlite3-uuid.c"

// Some SQLite API functions take a pointer to a function that frees
// memory. Although we could add a C binding to a JavaScript function
// that calls sqlite3_free(), it is more efficient to pass the sqlite3_free
// function pointer directly. This function provides the C pointer to
// JavaScript.
void* EMSCRIPTEN_KEEPALIVE getSqliteFree() {
  return sqlite3_free;
}

// int sqlite3_wasm_extra_init(const char *z){
//   int nErr = 0;
//   nErr += sqlite3_auto_extension((void(*)())sqlite3_uuid_init);
//   return nErr ? SQLITE_ERROR : SQLITE_OK;
// }

int main() {
  int nErr = 0;
  sqlite3_initialize();
  nErr += sqlite3_auto_extension((void(*)())sqlite3_uuid_init);
  return nErr ? SQLITE_ERROR : SQLITE_OK;
}