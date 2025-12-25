#pragma once
#include <functional>
#include <any>
#include <vector>
#include "../core/ast.h"
#include "environment.h"
#include "../graphics/scene.h"
#include "../graphics/renderer.h"

// ... (Visitor and Stmt decls)

class Interpreter : public Visitor {
public:
    Interpreter(); // Constructor to init globals

    void interpret(const std::vector<std::unique_ptr<Stmt>>& statements);
    // ... visit methods ...
    void visitExpressionStmt(const Stmt& stmt) override;
    void visitSayHoStmt(const Stmt& stmt) override;
    void visitGiftStmt(const Stmt& stmt) override;

    void visitBinaryExpr(const Expr& expr) override;
    void visitGroupingExpr(const Expr& expr) override;
    void visitLiteralExpr(const Expr& expr) override;
    void visitVariableExpr(const Expr& expr) override;
    void visitCallExpr(const Expr& expr) override;

    // Public for NativeFunctions to access
    std::shared_ptr<HittableList> scene;
    std::shared_ptr<Mesh> pendingMesh; 
    Renderer renderer;

private:
    Environment environment;
    std::any lastValue;
    // ...
    std::any evaluate(const Expr& expr);
    void execute(const Stmt& stmt);
    bool isTruthy(const std::any& object);
    std::string stringify(const std::any& object);
};

// Callable interface
class Callable {
public:
    virtual ~Callable() = default;
    virtual int arity() = 0;
    virtual std::any call(Interpreter& interpreter, const std::vector<std::any>& arguments) = 0;
    virtual std::string toString() = 0;
};

class NativeFunction : public Callable {
    int arity_;
    std::function<std::any(Interpreter&, const std::vector<std::any>&)> function_;
    std::string name_;

public:
    NativeFunction(std::string name, int arity, std::function<std::any(Interpreter&, const std::vector<std::any>&)> function)
        : arity_(arity), function_(function), name_(name) {}

    int arity() override { return arity_; }
    std::any call(Interpreter& interpreter, const std::vector<std::any>& arguments) override {
        return function_(interpreter, arguments);
    }
    std::string toString() override { return "<native fn " + name_ + ">"; }
};
