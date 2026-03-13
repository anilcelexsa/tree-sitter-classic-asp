#include <tree_sitter/parser.h>
#include <ctype.h>
#include <string.h>

enum TokenType {
  ASP_DIRECTIVE_OPEN,
  ASP_EXPRESSION_OPEN,
  ASP_CODE_OPEN,
  ASP_CLOSE,
  INCLUDE_DIRECTIVE,
  SCRIPT_TAG_OPEN,
  SCRIPT_TAG_CLOSE,
  TEXT,
};

static bool scan_include_directive(TSLexer *lexer) {
  if (lexer->lookahead != '<') return false;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '!') return false;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '-') return false;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '-') return false;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '#') return false;
  lexer->advance(lexer, false);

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

static bool scan_asp_close(TSLexer *lexer) {
  if (lexer->lookahead != '%') return false;
  lexer->advance(lexer, false);
  if (lexer->lookahead != '>') return false;
  lexer->advance(lexer, false);
  return true;
}

static bool scan_text(TSLexer *lexer) {
  if (lexer->lookahead == '\0') return false;

  while (lexer->lookahead != '\0') {
    if (lexer->lookahead == '<') {
      // Check for ASP or include
      if (lexer->lookahead == '<') {
        int pos = 0;
        lexer->mark_end(lexer);
        lexer->advance(lexer, false);

        // Check for <!--#include
        if (lexer->lookahead == '!') {
          lexer->advance(lexer, false);
          if (lexer->lookahead == '-') {
            return true; // Found text before include
          }
        }
        // Check for <%
        if (lexer->lookahead == '%') {
          return true; // Found text before ASP block
        }
      }
    }
    lexer->advance(lexer, false);
  }
  return true;
}

bool tree_sitter_classic_asp_external_scanner_scan(
    TSLexer *lexer,
    const bool *valid_symbols) {

  while (isspace(lexer->lookahead)) {
    lexer->skip(lexer);
  }

  if (valid_symbols[INCLUDE_DIRECTIVE] && lexer->lookahead == '<') {
    if (scan_include_directive(lexer)) {
      lexer->result_symbol = INCLUDE_DIRECTIVE;
      return true;
    }
  }

  if (valid_symbols[ASP_DIRECTIVE_OPEN] && lexer->lookahead == '<') {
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

  if (valid_symbols[ASP_EXPRESSION_OPEN] && lexer->lookahead == '<') {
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

  if (valid_symbols[ASP_CODE_OPEN] && lexer->lookahead == '<') {
    lexer->advance(lexer, false);
    if (lexer->lookahead == '%') {
      lexer->advance(lexer, false);
      lexer->result_symbol = ASP_CODE_OPEN;
      return true;
    }
  }

  if (valid_symbols[ASP_CLOSE]) {
    if (scan_asp_close(lexer)) {
      lexer->result_symbol = ASP_CLOSE;
      return true;
    }
  }

  if (valid_symbols[TEXT]) {
    if (scan_text(lexer)) {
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
