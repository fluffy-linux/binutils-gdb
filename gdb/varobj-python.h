/* Variable objects, as Python's pretty printers see them.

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

#ifndef GDB_VAROBJ_PYTHON_H
#define GDB_VAROBJ_PYTHON_H

#include "varobj.h"
#include "varobj-iter.h"
#include "expression.h"
#include "frame-id.h"
#include <optional>

/* Python's PyObject, which GDB itself doesn't know: Python scripting is in
   libgdb-python.so.  */
struct _object;

/* Every root variable has one of these structures saved in its
   varobj.  */
struct varobj_root
{
  /* The expression for this parent.  */
  expression_up exp;

  /* Cached arch from exp, for use in case exp gets invalidated.  */
  struct gdbarch *gdbarch = nullptr;

  /* Cached language from exp, for use in case exp gets invalidated.  */
  const struct language_defn *language_defn = nullptr;

  /* Block for which this expression is valid.  */
  const struct block *valid_block = NULL;

  /* The frame for this expression.  This field is set iff valid_block is
     not NULL.  */
  struct frame_id frame = null_frame_id;

  /* The global thread ID that this varobj_root belongs to.  This field
     is only valid if valid_block is not NULL.
     When not 0, indicates which thread 'frame' belongs to.
     When 0, indicates that the thread list was empty when the varobj_root
     was created.  */
  int thread_id = 0;

  /* If true, the -var-update always recomputes the value in the
     current thread and frame.  Otherwise, variable object is
     always updated in the specific scope/thread/frame.  */
  bool floating = false;

  /* Flag that indicates validity: set to false when this varobj_root refers
     to symbols that do not exist anymore.  */
  bool is_valid = true;

  /* Set to true if the varobj was created as tracking a global.  */
  bool global = false;

  /* Language-related operations for this variable and its
     children.  */
  const struct lang_varobj_ops *lang_ops = NULL;

  /* The varobj for this root node.  */
  struct varobj *rootvar = NULL;
};

/* Dynamic part of varobj.  */

struct varobj_dynamic
{
  /* Whether the children of this varobj were requested.  This field is
     used to decide if dynamic varobj should recompute their children.
     In the event that the frontend never asked for the children, we
     can avoid that.  */
  bool children_requested = false;

  /* The pretty-printer constructor.  If NULL, then the default
     pretty-printer will be looked up.  If None, then no
     pretty-printer will be installed.  */
  struct _object *constructor = NULL;

  /* The pretty-printer that has been constructed.  If NULL, then a
     new printer object is needed, and one will be constructed.  */
  struct _object *pretty_printer = NULL;

  /* The iterator returned by the printer's 'children' method, or NULL
     if not available.  */
  std::unique_ptr<varobj_iter> child_iter;

  /* We request one extra item from the iterator, so that we can
     report to the caller whether there are more items than we have
     already reported.  However, we don't want to install this value
     when we read it, because that will mess up future updates.  So,
     we stash it here instead.  */
  std::unique_ptr<varobj_item> saved_item;
};

/* How a pretty printer says a value is printed.  */

struct varobj_value_text
{
  std::string thevalue;
  struct type *type = nullptr;
  long len = 0;
  gdb::unique_xmalloc_ptr<char> encoding;
  CORE_ADDR str_addr = 0;
  bool string_print = false;
};

/* What varobj.c has libgdb-python.so do (python/py-varobj.c).  */

struct varobj_python_ops
{
  gdb::unique_xmalloc_ptr<char> (*get_display_hint) (const varobj *var);
  std::unique_ptr<varobj_iter> (*get_iterator)
    (varobj *var, const value_print_options *opts);

  /* Create and install a visualizer for VAR, if appropriate.  */
  void (*install_new_value_visualizer) (varobj *var);

  void (*set_visualizer) (varobj *var, const char *visualizer);
  void (*free_visualizer) (varobj *var);

  /* Set TEXT, or return all that is to be printed.  */
  std::optional<std::string> (*get_value_text)
    (const varobj *var, struct value *&value, string_file &stb,
     value_print_options &opts, varobj_value_text &text);
};

/* Null without that library.  */
extern const varobj_python_ops *varobj_python;

/* True if we want to allow Python-based pretty-printing.  */
extern bool varobj_pretty_printing;

#endif /* GDB_VAROBJ_PYTHON_H */
