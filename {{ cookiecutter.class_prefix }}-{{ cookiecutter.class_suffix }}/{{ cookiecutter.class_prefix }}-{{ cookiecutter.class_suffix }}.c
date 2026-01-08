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

#include "{{ cookiecutter.class_prefix|lower }}-{{ cookiecutter.class_suffix|replace('.','-')|replace('_','-')|lower }}.h"
/*
 * Potentially, include other headers on which this header depends.
 */

/* Properties */
enum
{
  PROP_0,
  PROP_PLACEHOLDER
};

{% if cookiecutter.with_private -%}
/* Private structure definition. */
typedef struct
{
  gint placeholder;

} {{ typestruct_name }}Private;

{% endif -%}
/*
 * forward definitions
 */
{% if cookiecutter.with_private -%}
G_DEFINE_TYPE_WITH_PRIVATE ({{ typestruct_name }}, {{ function_prefix }}, {{ cookiecutter.class_parent_type }})
{% else -%}
G_DEFINE_TYPE ({{ typestruct_name }}, {{ function_prefix }}, {{ cookiecutter.class_parent_type }})
{% endif %}
{% if cookiecutter.with_cleanup -%}
static void
{{ function_prefix }}_dispose (GObject *gobject)
{
  /* Example code */
  //  {{ typestruct_name }} * db = {{ type_prefix }}(gobject);
  //  {{ typestruct_name }}Private *priv = {{ function_prefix }}_get_instance_private (gobject);

  //  g_clear_object (&priv->object_example);

  G_OBJECT_CLASS ({{ function_prefix }}_parent_class)->dispose (gobject);
}

static void
{{ function_prefix }}_finalize (GObject *gobject)
{
  /* Example code */
  //  {{ typestruct_name }} * db = {{ type_prefix }}(gobject);
  //  {{ typestruct_name }}Private *priv = {{ function_prefix }}_get_instance_private({{ type_prefix }}(gobject));

  G_OBJECT_CLASS ({{ function_prefix }}_parent_class)->finalize (gobject);
}

{% endif -%}
{% if cookiecutter.with_properties -%}
static void
{{ function_prefix }}_set_property (GObject * object, guint prop_id,
    const GValue * value, GParamSpec * pspec)
{
  {{ typestruct_name }}Private *priv;
  g_return_if_fail({{ cookiecutter.class_prefix|upper }}_IS_{{ type_suffix }}(object));
  priv = {{ function_prefix }}_get_instance_private ({{ type_prefix }}(object));

  switch (prop_id) {
    case PROP_PLACEHOLDER:
      priv->placeholder = g_value_get_int(value);
      break;
    default:
      G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
      break;
  }
}

static void
{{ function_prefix }}_get_property (GObject * object, guint prop_id,
    GValue * value, GParamSpec * pspec)
{
  {{ typestruct_name }}Private *priv;
  g_assert({{ cookiecutter.class_prefix|upper }}_IS_{{ type_suffix }}(object));
  priv = {{ function_prefix }}_get_instance_private ({{ type_prefix }}(object));

  switch (prop_id) {
    case PROP_PLACEHOLDER:
      g_value_set_int (value, priv->placeholder);
      break;
    default:
      G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
      break;
  }
}

{% endif -%}
static void
{{ function_prefix }}_class_init ({{ typestruct_name }}Class *klass)
{
{% if cookiecutter.with_cleanup or cookiecutter.with_properties  %}
  GObjectClass *object_class = G_OBJECT_CLASS (klass);
{% endif -%}
{% if cookiecutter.with_cleanup %}
  object_class->dispose = {{ function_prefix }}_dispose;
  object_class->finalize = {{ function_prefix }}_finalize;
{% endif -%}
{% if cookiecutter.with_properties %}
  object_class->set_property = {{ function_prefix }}_set_property;
  object_class->get_property = {{ function_prefix }}_get_property;

  g_object_class_install_property (object_class, PROP_PLACEHOLDER,
                                   g_param_spec_int ("placeholer", "Placeholder", "Just a Placeholder property",
                                                     0, G_MAXINT, 0, G_PARAM_READWRITE));
{% endif -%}
}

static void
{{ function_prefix }}_init ({{ typestruct_name }} *self)
{
{% if cookiecutter.with_private %}
  {{ typestruct_name }}Private *priv = {{ function_prefix }}_get_instance_private (self);

  priv->placeholder = 0;
{% endif %}
}

{% if cookiecutter.with_constructor -%}
{{ typestruct_name }} *{{ function_prefix }}_new (void)
{
  return g_object_new ({{ function_prefix }}_get_type (),
                       NULL);
}

{% endif -%}
{% if cookiecutter.with_copy -%}
/**
 * {{ function_prefix }}_copy
 * @self:
 *
 * Returns: (nullable) (transfer full):
 **/
{{ typestruct_name }} *{{ function_prefix }}_copy ({{ typestruct_name }} * self)
{
  g_return_val_if_fail({{ cookiecutter.class_prefix|upper }}_IS_{{ type_suffix }}(self), NULL);

{# TODO: Add real copy function here! And: make it conditional! #}
  {{ typestruct_name }}Private *priv = {{ function_prefix }}_get_instance_private (self);
  {{ typestruct_name }} * new_obj = g_object_new ({{ function_prefix }}_get_type (), NULL);
  {{ typestruct_name }}Private *new_priv = {{ function_prefix }}_get_instance_private (new_obj);

  return new_obj;
}
{% endif %}
