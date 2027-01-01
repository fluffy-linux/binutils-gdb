/* Python scripting from a library of its own, libgdb-python.so.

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

/* Python scripting is all in that library, and the library alone is linked
   with Python.  Without it, what is here are the commands that say so:
   python.c as it is without Python.  */
#undef HAVE_PYTHON

#include "python.c"
#include <dlfcn.h>
#include <libintl.h>
#include "late-library.h"

/* See python.h.  (GDB wants it with the library and without.)  */
cmd_list_element *python_cmd_element = nullptr;

#define LIBGDB_PYTHON "libgdb-python.so"
LATE_LIBRARY_NOTE (python_note, "python", "Python scripting", LIBGDB_PYTHON);

INIT_GDB_FILE (python_plugin)
{
  /* RTLD_GLOBAL: Python's extension modules look for Python's functions
     in what is loaded.  */
  void *library = dlopen (LIBGDB_PYTHON, RTLD_NOW | RTLD_GLOBAL);

  if (library == nullptr)
    {
      const char *why = dlerror ();

      /* That it isn't installed is no fault.  (glibc has no other sign for
	 it than its message, which it translates.)  */
      std::string absent = string_printf
	("%s: %s", LIBGDB_PYTHON,
	 dgettext ("libc", "cannot open shared object file"));
      if (!startswith (why, absent.c_str ()))
	warning (_("No Python scripting: %s"), why);
      _initialize_python ();
      return;
    }

  auto init = (gdb_python_init_ftype *) dlsym (library, "gdb_python_init");
  gdb_assert (init != nullptr);
  set_extension_language_python (init ());
}
