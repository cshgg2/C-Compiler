#pragma once
#include "lexer.h"
#include "ast.h"

/*
解析器，获取词法分析器Lexer提供的标记流，
通过递归下降的方式，生成对应的生成抽象语法树AST
*/

class Parser{        
private:             
  Lexer &lexer;

public:
  Parser(Lexer &lexer) : lexer(lexer){
    Advance(); //获取第一个标记

  }

  std::shared_ptr<Program>ParseProgram(); //解析程序入口方法，返回AST

private:
  std::shared_ptr<Expr>ParseExpr(); //解析表达式
  std::shared_ptr<Expr>ParseTerm(); //解析术语
  std::shared_ptr<Expr>ParseFactor(); //解析因子

  //消费token的函数
  bool Expect(TokenType tokenType);  //检测当前token是否是该类型，只检测不消费
  bool Consume(TokenType tokenType); //检测，并消费
  void Advance(); //消费一个token

  Token tok; //拿到一个token
};