#include "codegen.h"
#include "llvm/IR/Verifier.h"
#include "codegen.h" 

using namespace llvm;

/* llvm在ir的层面上就能够进行常量折叠，编译的版本是Release and Debug Symbol
define i32 @main() {
entry:
  %0 = call i32 (ptr, ...) @printf(ptr @0, i32 4)
  %1 = call i32 (ptr, ...) @printf(ptr @1, i32 10)
  %2 = call i32 (ptr, ...) @printf(ptr @2, i32 -1)
  ret i32 0
}
*/

llvm::Value *CodeGen::VisitProgram(Program *p){
    // 声明打印函数printf
    auto printFuncType = FunctionType::get(irBuilder.getInt32Ty(), {irBuilder.getInt8PtrTy()}, true);
    auto printFunc = Function::Create(printFuncType, GlobalValue::ExternalLinkage, "printf", module.get());

    // mian，放入所有的表达式
    auto mFuncType = FunctionType::get(irBuilder.getInt32Ty(), false);
    auto mFunc = Function::Create(mFuncType, GlobalValue::ExternalLinkage, "main", module.get());
    BasicBlock *entryBB = BasicBlock::Create(context, "entry", mFunc);
    irBuilder.SetInsertPoint(entryBB); 

    for(auto &expr : p->exprVec){
        llvm::Value *p = expr->Accept(this); //打印表达式的值
        irBuilder.CreateCall(printFunc, {irBuilder.CreateGlobalStringPtr("expr val: %d\n"), p});
        
    }

    // 返回指令
    llvm::Value *ret = irBuilder.CreateRet(irBuilder.getInt32(0));
    verifyFunction(*mFunc);

    module->print(llvm::outs(), nullptr);
    return ret;
} 

llvm::Value *CodeGen::VisitBinaryExpr(BinaryExpr *binaryExpr) {
    llvm::Value *left = binaryExpr->left->Accept(this);
    llvm::Value *right = binaryExpr->right->Accept(this);

    switch(binaryExpr->op){
      case Opcode::add:{
            return irBuilder.CreateNSWAdd(left, right);
        }
        case Opcode::sub:{
            return irBuilder.CreateNSWSub(left, right);
        }
        case Opcode::mul:{
            return irBuilder.CreateNSWMul(left, right); 
        }
        case Opcode::div:{
            return irBuilder.CreateSDiv(left, right);
        }
        default:
          break;
    }

    return nullptr;
}   


llvm::Value *CodeGen::VisitFactorExpr(FactorExpr *factorExpr) {
    return irBuilder.getInt32(factorExpr->number);
}


