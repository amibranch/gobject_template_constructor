{% set type_suffix = cookiecutter.class_suffix|replace(".", "_")|replace("-", "_")|upper -%}
{% set function_suffix = cookiecutter.class_suffix|replace(".", "_")|replace("-", "_")|lower-%}
{% set type_prefix = cookiecutter.class_prefix|upper  + '_' + type_suffix -%}
{% set type = cookiecutter.class_prefix|upper  + '_TYPE_' + type_suffix -%}
{% set function_prefix = cookiecutter.class_prefix|lower + '_' + function_suffix -%}
{% set class_suffix_list = [] -%}
{% for item in cookiecutter.class_suffix.split('-') -%}
{{ class_suffix_list.append(item|capitalize) or '' -}}
{% endfor -%}
{% set typestruct_name = cookiecutter.class_prefix|capitalize  + class_suffix_list|join() -%}
/*
 * This file is part of {{ cookiecutter.project_name }}
 * Copyright {% now 'local', '%Y' %} {{ cookiecutter.author }}
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the “Software”), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

/* inclusion guard */
#ifndef __{{ type_prefix }}_H__
#define __{{ type_prefix }}_H__

#include <glib-object.h>
/*
 * Potentially, include other headers on which this header depends.
 */

G_BEGIN_DECLS

/*
 * Type declaration.
 */
#define {{ type }} {{ function_prefix }}_get_type ()
G_DECLARE_DERIVABLE_TYPE ({{ typestruct_name }}, {{ function_prefix }}, {{ cookiecutter.class_prefix|upper }}, {{ type_suffix }}, {{ cookiecutter.class_parent }})

struct _{{ typestruct_name }}Class
{
  {{ cookiecutter.class_parent }}Class parent_class;

  /* Padding to allow adding up to 12 new virtual functions without
   * breaking ABI. */
  gpointer padding[12];
};

{% if cookiecutter.with_constructor or cookiecutter.with_copy -%}
/*
 * Method definitions.
 */
{% endif -%}
{% if cookiecutter.with_constructor -%}
{{ typestruct_name }} *{{ function_prefix }}_new (void);

{% endif -%}
{% if cookiecutter.with_copy -%}
{{ typestruct_name }} *{{ function_prefix }}_copy ({{ typestruct_name }} * self);

{% endif -%}
G_END_DECLS

#endif /* __{{ type_prefix  }}_H__ */

