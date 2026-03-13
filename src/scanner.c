#include <tree_sitter/parser.h>
#include <ctype.h>
#include <string.h>

enum TokenType {
  ASP_DIRECTIVE_OPEN,
  ASP_EXPRESSION_OPEN,
  ASP_CODE_OPEN,
  ASP_CLOSE,
  INCLUDE_DIRECTIVE,
  SCRIPT_BODY,
  TEXT,
};

static bool scan_while(TSLexer *lexer, bool (*cond)(int32_t)) {
  while (cond(lexer->lookahead) && lexer->lookahead != '\0') {
    lexer->advance(lexer, false);
  }
  return lexer->lookahead != '\0';
}

static bool scan_include_directive(TSLexer *lexer) {
  if (lexer->lookahead != '<') return false;

  int32_t saved_pos = lexer->lookahead;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '!') {
    return false;
  }
  lexer->advance(lexer, false);
  if (lexer->lookahead != '-') return false;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '-') return false;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '#') return false;

  // Consume until -->
  while (lexer->lookahead != '\0') {
    if (lexer->lookahead == '-') {
      lexer->advance(lexer, false);
      if (lexer->lookahead == '-') {
        lexer->advance(lexer, false);
        if (lexer->lookahead == '>') {
          lexer->advance(lexer, false);
          return true;
        }
      }
    } else {
      lexer->advance(lexer, false);
    }
  }
  return false;
}

static bool scan_script_body(TSLexer *lexer) {
  // Scan content until we hit %>
  while (lexer->lookahead != '\0') {
    if (lexer->lookahead == '%') {
      lexer->advance(lexer, false);
      if (lexer->lookahead == '>') {
        // Don't consume the %>, just stop
        return true;
      }
    } else {
      lexer->advance(lexer, false);
    }
  }
  return true;
}

static bool scan_text_content(TSLexer *lexer) {
  // Scan until we find <% or <!--#include
  while (lexer->lookahead != '\0') {
    if (lexer->lookahead == '<') {
      lexer->advance(lexer, false);
      // Check what follows
      if (lexer->lookahead == '%' ||
          (lexer->lookahead == '!' && /* rough check for include */1)) {
        return true; // Stop, found a tag
      }
      // Not a tag start, continue scanning
    } else {
      lexer->advance(lexer, false);
    }
  }
  return true;
}

bool tree_sitter_classic_asp_external_scanner_scan(
    TSLexer *lexer,
    const bool *valid_symbols) {

  // Skip whitespace
  while (isspace(lexer->lookahead)) {
    lexer->skip(lexer);
  }

  // Try to match include directive first
  if (valid_symbols[INCLUDE_DIRECTIVE]) {
    lexer->mark_end(lexer);
    if (scan_include_directive(lexer)) {
      lexer->result_symbol = INCLUDE_DIRECTIVE;
      return true;
    }
  }

  // Check for ASP directive <%@
  if (valid_symbols[ASP_DIRECTIVE_OPEN] && lexer->lookahead == '<') {
    lexer->mark_end(lexer);
    lexer->advance(lexer, false);
    if (lexer->lookahead == '%') {
      lexer->advance(lexer, false);
      if (lexer->lookahead == '@') {
        lexer->advance(lexer, false);
        lexer->result_symbol = ASP_DIRECTIVE_OPEN;
        return true;
      }
    }
  }

  // Check for ASP expression <%=
  if (valid_symbols[ASP_EXPRESSION_OPEN] && lexer->lookahead == '<') {
    lexer->mark_end(lexer);
    lexer->advance(lexer, false);
    if (lexer->lookahead == '%') {
      lexer->advance(lexer, false);
      if (lexer->lookahead == '=') {
        lexer->advance(lexer, false);
        lexer->result_symbol = ASP_EXPRESSION_OPEN;
        return true;
      }
    }
  }

  // Check for ASP code <%
  if (valid_symbols[ASP_CODE_OPEN] && lexer->lookahead == '<') {
    lexer->mark_end(lexer);
    lexer->advance(lexer, false);
    if (lexer->lookahead == '%') {
      lexer->advance(lexer, false);
      lexer->result_symbol = ASP_CODE_OPEN;
      return true;
    }
  }

  // Check for ASP close %>
  if (valid_symbols[ASP_CLOSE]) {
    if (lexer->lookahead == '%') {
      lexer->mark_end(lexer);
      lexer->advance(lexer, false);
      if (lexer->lookahead == '>') {
        lexer->advance(lexer, false);
        lexer->result_symbol = ASP_CLOSE;
        return true;
      }
    }
  }

  // Scan script body content (between delimiters)
  if (valid_symbols[SCRIPT_BODY]) {
    lexer->mark_end(lexer);
    if (scan_script_body(lexer)) {
      lexer->result_symbol = SCRIPT_BODY;
      return true;
    }
  }

  // Scan text content (outside ASP blocks)
  if (valid_symbols[TEXT]) {
    lexer->mark_end(lexer);
    if (scan_text_content(lexer)) {
      lexer->result_symbol = TEXT;
      return true;
    }
  }

  return false;
}

unsigned tree_sitter_classic_asp_external_scanner_serialize(
    TSLexer *lexer,
    char *buffer) {
  return 0;
}

void tree_sitter_classic_asp_external_scanner_deserialize(
    TSLexer *lexer,
    const char *buffer,
    unsigned length) {
}

void tree_sitter_classic_asp_external_scanner_destroy(void *payload) {
}

void *tree_sitter_classic_asp_external_scanner_create(void) {
  return NULL;
}
