/* Libraries that GDB opens when it needs them.

   Copyright (C) 2027 Free Software Foundation, Inc.

   This file is part of GDB.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

#ifndef GDB_LATE_LIBRARY_H
#define GDB_LATE_LIBRARY_H

#include "gdbsupport/gdb-dlfcn.h"

/* Say in GDB's ELF file that it may open the library SONAME, and what for:
   https://uapi-group.org/specifications/specs/elf_dlopen_metadata/  */

#define LATE_LIBRARY_NOTE(NAME, FEATURE, DESCRIPTION, SONAME)		\
  static const struct							\
  {									\
    unsigned int namesz, descsz, type;					\
    char vendor[4];							\
    char json[sizeof (LATE_LIBRARY_JSON (FEATURE, DESCRIPTION, SONAME))]; \
  } NAME __attribute__ ((used, aligned (4), section (".note.dlopen")))	\
    = { 4, sizeof (LATE_LIBRARY_JSON (FEATURE, DESCRIPTION, SONAME)),	\
	0x407c0c0a, { 'F', 'D', 'O', 0 },				\
	LATE_LIBRARY_JSON (FEATURE, DESCRIPTION, SONAME) }

#define LATE_LIBRARY_JSON(FEATURE, DESCRIPTION, SONAME)			\
  "[{\"feature\":\"" FEATURE "\",\"description\":\"" DESCRIPTION	\
  "\",\"priority\":\"recommended\",\"soname\":[\"" SONAME "\"]}]"

/* Set FUNCTION to the function SYMBOL of LIBRARY.  */

template<typename T>
static inline void
late_library_symbol (const gdb_dlhandle_up &library, const char *symbol,
		     T &function)
{
  function = (T) gdb_dlsym (library, symbol);
  if (function == nullptr)
    error (_("Missing symbol: %s"), symbol);
}

#endif /* GDB_LATE_LIBRARY_H */
