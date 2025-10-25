# Parser
There are two main parts to this part of compiler.
Main one is the Parser, which takes all the tokens from the scanner and makes some order from them.
Second part is the AST - *Abstract syntax tree*.
Parser parses all the tokens into the AST structure.
The root of AST is then sent to the semantics.

## Parser code
Parser has two important functions, that are responsible for converting tokens to AST.
First function is `next_token()`.
This function is responsible for checking if the next token exists or if the parsing should be ended.
It also tracks the previous token and overwrites it with the new one.

Second function is `process_token()`.
This function expects some specific token based on the previous tokens and evaluates if the sended one is correct.
If not, raises syntax error.

Except these two functions, there are another parsing functions that help with parsing specific tokens.
Everything is wrapped with the `parse()` function.

## AST code
Ast has all the functions for creating specific nodes in AST.
There are more functions like freeing the AST or printing the AST.

## Example of use
The code bellow shows the basic implementation of parser.
It is connected to scanner and creates AST.
`print_ast()` function can be used for seeing the tree structure.

```c
// the reader should be initialized before this

parser* parser;
ast_node* ast_root;

parser = parser_init(reader);
if (!parser) {...} // error handeling

ast_root = parse(parser); // does the parsing and stores everything in root
if (ast_root != NULL) {
    print_ast(ast_root, 0); // prints the AST in readable format
}

free_ast(ast_root);
parser_dispose(parser);
... // other freeing functions
```

### Example of output

This is the expression to be parsed: `5 + 6 * (9 - 4)`.
The final output from the `print_ast()` function looks like this:
```
BinaryOp (+)
  Number (5.000000)
  BinaryOp (*)
    Number (6.000000)
    BinaryOp (-)
      Number (9.000000)
      Number (4.000000)
```