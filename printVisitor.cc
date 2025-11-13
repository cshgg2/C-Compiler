#include "printVisitor.h"

PrintVisitor::PrintVisitor(std::shared_ptr<Program> program){
    VisitProgram(program.get());
}

llvm::Value *PrintVisitor::VisitProgram(Program *p){
    for(auto &expr : p->exprVec){
        expr->Accept(this);
        llvm::outs() << "\n";
    }
    return nullptr;  
}

llvm::Value *PrintVisitor::VisitBinaryExpr(BinaryExpr *binaryExpr){
    binaryExpr->left->Accept(this);

    switch(binaryExpr->op){
        case Opcode::add:{
            llvm::outs() << " + ";
            break;
        }
        case Opcode::sub:{
            llvm::outs() << " - ";
            break;
        }
        case Opcode::mul:{
            llvm::outs() << " * ";
            break;
        }
        case Opcode::div:{
            llvm::outs() << " / ";
            break;
        }
          default:
            break;
    }

    return nullptr;

}

llvm::Value *PrintVisitor::VisitFactorExpr(FactorExpr *factorExpr){
    llvm::outs() << factorExpr->number;

    return nullptr;
}