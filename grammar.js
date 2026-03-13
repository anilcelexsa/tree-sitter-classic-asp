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
    $.script_body,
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

    directive_block: $ =>
      seq(
        $.asp_directive_open,     // <%@
        optional($.script_body),
        $.asp_close               // %>
      ),

    expression_block: $ =>
      seq(
        $.asp_expression_open,    // <%=
        optional($.script_body),
        $.asp_close               // %>
      ),

    code_block: $ =>
      seq(
        $.asp_code_open,          // <%
        optional($.script_body),
        $.asp_close               // %>
      ),
  }
});
