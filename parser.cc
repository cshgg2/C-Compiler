#include "parser.h"

/*
prog : (expr? ";")*
expr : term (("+" | "-") term)* ;
term : factor (("*" | "/") factor)* ;
factor : number | "(" expr ")" ;
number: ([0-9])+ ;
*/

/*
这个文件实现了递归下降解析器的核心逻辑，能够解析简单的算术表达式（包括加减乘除和括号）。
解析器通过递归调用方法，按照语法规则逐步解析标记流，并构造对应的抽象语法树（AST）。
支持左结合运算符的解析（如加法、减法、乘法、除法）。
*/

std::shared_ptr<Program>Parser::ParseProgram(){
  // while(true) ... exit??
  // tok -> eof;
  std::vector<std::shared_ptr<Expr>> exprVec;
  while(tok.tokenType != TokenType::eof){
    if(tok.tokenType == TokenType::semi){ //跳过分号
      Advance();
      continue;
    }
    auto expr = ParseExpr();
    exprVec.push_back(expr); 
  }
  auto program = std::make_shared<Program>(); //创建一个程序对象
  program -> exprVec = std::move(exprVec);
  return program; //返回一个包含所有表达式的Program对象
}

//左结合
std::shared_ptr<Expr>Parser::ParseExpr(){ //parser项
  auto left = ParseTerm();
  while(tok.tokenType == TokenType::plus || tok.tokenType == TokenType::minus){
    Opcode op;
    if(tok.tokenType == TokenType::plus){ //拿到op，左孩子有了
      op = Opcode::add;
    }else{
      op = Opcode::sub; 
    }

    Advance(); //消费加减
    auto binaryExpr = std::make_shared<BinaryExpr>();
    binaryExpr->op = op;
    binaryExpr->left = left;
    binaryExpr->right = ParseTerm();

    left = binaryExpr;
  }
  return left;
}

//左结合
std::shared_ptr<Expr>Parser::ParseTerm(){
  auto left = ParseFactor();
  while(tok.tokenType == TokenType::star || tok.tokenType == TokenType::slash){
    Opcode op;
    if(tok.tokenType == TokenType::star){ //拿到op，左孩子有了
      op = Opcode::mul;
    }else{
      op = Opcode::div; 
    }

    Advance(); //消费加减
    auto binaryExpr = std::make_shared<BinaryExpr>();
    binaryExpr->op = op;
    binaryExpr->left = left;
    binaryExpr->right = ParseFactor();

    left = binaryExpr;
  }
  return left;
}

std::shared_ptr<Expr>Parser::ParseFactor(){
  if(tok.tokenType == TokenType::l_parent){
    Advance();
    auto expr = ParseExpr();
    assert(Expect(TokenType::r_parent));
    Advance();
    return expr;
  }
  else{
    auto factor = std::make_shared<FactorExpr>();
    factor->number = tok.value;
    Advance();
    return factor;
  }
}

bool Parser::Expect(TokenType tokenType){
  if(tok.tokenType == tokenType){
    return true;
  }
  return false;
}

bool Parser::Consume(TokenType tokenType){
  if(Expect(tokenType)){
    Advance();
    return true;
  }
  return false;
}

void Parser::Advance(){
  lexer.NextToken(tok);
}