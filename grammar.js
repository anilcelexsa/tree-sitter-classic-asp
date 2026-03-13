module.exports = grammar({
  name: 'classic_asp',

  extras: $ => [],

  externals: $ => [
    $.text,
    $.include_directive,
    $.asp_directive_open,
    $.asp_expression_open,
    $.asp_code_open,
    $.asp_close,
  ],

  rules: {
    source_file: $ =>
      repeat(choice(
        $.text,
        $.include_directive,
        $.directive_block,
        $.expression_block,
        $.code_block
      )),

    include_directive: $ => {
      // <!--#include file="..." --> is handled by scanner as external token
      return $.include_directive;
    },

    directive_block: $ =>
      seq(
        $.asp_directive_open,    // <%@
        optional($.script_body),
        $.asp_close              // %>
      ),

    expression_block: $ =>
      seq(
        $.asp_expression_open,   // <%=
        optional($.script_body),
        $.asp_close              // %>
      ),

    code_block: $ =>
      seq(
        $.asp_code_open,         // <%
        optional($.script_body),
        $.asp_close              // %>
      ),

    script_body: $ =>
      /[^%]|%(?!>)/,    // Match any char except %, or % not followed by >
  }
});
