/*
 * This is part of HarfBuzz, a text shaping library.
 *
 * Permission is hereby granted, without written agreement and without
 * license or royalty fees, to use, copy, modify, and distribute this
 * software and its documentation for any purpose, provided that the
 * above copyright notice and the following two paragraphs appear in
 * all copies of this software.
 *
 * IN NO EVENT SHALL THE COPYRIGHT HOLDER BE LIABLE TO ANY PARTY FOR
 * DIRECT, INDIRECT, SPECIAL, INCIDENTAL, OR CONSEQUENTIAL DAMAGES
 * ARISING OUT OF THE USE OF THIS SOFTWARE AND ITS DOCUMENTATION, EVEN
 * IF THE COPYRIGHT HOLDER HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH
 * DAMAGE.
 *
 * THE COPYRIGHT HOLDER SPECIFICALLY DISCLAIMS ANY WARRANTIES, INCLUDING,
 * BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR A PARTICULAR PURPOSE.  THE SOFTWARE PROVIDED HEREUNDER IS
 * ON AN "AS IS" BASIS, AND THE COPYRIGHT HOLDER HAS NO OBLIGATION TO
 * PROVIDE MAINTENANCE, SUPPORT, UPDATES, ENHANCEMENTS, OR MODIFICATIONS.
 */

#include "hb-test.h"

#include <sys/resource.h>

/* Unit tests for hb-graphite2.cc: the library, opened when needed. */

static hb_bool_t
shape (hb_face_t *face, const char * const *shapers)
{
  hb_font_t *font = hb_font_create (face);
  hb_buffer_t *buffer = hb_buffer_create ();
  hb_bool_t shaped;

  hb_buffer_add_utf8 (buffer, "abc", -1, 0, -1);
  hb_buffer_guess_segment_properties (buffer);
  shaped = hb_shape_full (font, buffer, NULL, 0, shapers);
  g_assert_cmpuint (hb_buffer_get_length (buffer), >, 0);

  hb_buffer_destroy (buffer);
  hb_font_destroy (font);
  return shaped;
}

static void
test_graphite2 (void)
{
  static const char *graphite2[] = {"graphite2", NULL};
  hb_face_t *opentype = hb_test_open_font_file ("fonts/Roboto-Regular.abc.ttf");
  hb_face_t *without = hb_test_open_font_file ("fonts/graphite2-small.ttf");
  hb_face_t *with = hb_test_open_font_file ("fonts/graphite2-small.ttf");
  struct rlimit limit, none;

  /* Not a font of Graphite's. */
  g_assert_false (shape (opentype, graphite2));

  /* While no file can be opened, the library can't: the font is shaped as
   * any other. */
  g_assert_cmpint (getrlimit (RLIMIT_NOFILE, &limit), ==, 0);
  none = limit;
  none.rlim_cur = 0;
  g_assert_cmpint (setrlimit (RLIMIT_NOFILE, &none), ==, 0);
  g_assert_false (shape (without, graphite2));
  g_assert_true (shape (without, NULL));
  g_assert_cmpint (setrlimit (RLIMIT_NOFILE, &limit), ==, 0);

  g_assert_true (shape (with, graphite2));

  hb_face_destroy (opentype);
  hb_face_destroy (without);
  hb_face_destroy (with);
}

int
main (int argc, char **argv)
{
  hb_test_init (&argc, &argv);

  hb_test_add (test_graphite2);

  return hb_test_run ();
}
