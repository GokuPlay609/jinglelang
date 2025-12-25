#pragma once
#include <string>
#include <vector>
#include <memory>
#include "lexer.h"

// Base Visitor class
class Expr;
class Stmt;

class Visitor {
public:
    virtual void visitExpressionStmt(const Stmt& stmt) = 0;
    virtual void visitSayHoStmt(const Stmt& stmt) = 0;
    virtual void visitGiftStmt(const Stmt& stmt) = 0;
    
    virtual void visitBinaryExpr(const Expr& expr) = 0;
    virtual void visitGroupingExpr(const Expr& expr) = 0;
    virtual void visitLiteralExpr(const Expr& expr) = 0;
    virtual void visitVariableExpr(const Expr& expr) = 0;
    virtual void visitCallExpr(const Expr& expr) = 0;
};

// --- Expressions ---
class Expr {
public:
    virtual ~Expr() = default;
    virtual void accept(Visitor& visitor) const = 0;
};

class BinaryExpr : public Expr {
public:
    std::unique_ptr<Expr> left;
    Token op;
    std::unique_ptr<Expr> right;
    
    BinaryExpr(std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right)
        : left(std::move(left)), op(op), right(std::move(right)) {}
        
    void accept(Visitor& visitor) const override { visitor.visitBinaryExpr(*this); }
};

class GroupingExpr : public Expr {
public:
    std::unique_ptr<Expr> expression;
    
    GroupingExpr(std::unique_ptr<Expr> expression)
        : expression(std::move(expression)) {}

    void accept(Visitor& visitor) const override { visitor.visitGroupingExpr(*this); }
};

class LiteralExpr : public Expr {
public:
    std::string value; // Store everything as string for simplicity in V1
    
    LiteralExpr(std::string value) : value(value) {}
    
    void accept(Visitor& visitor) const override { visitor.visitLiteralExpr(*this); }
};

class VariableExpr : public Expr {
public:
    Token name;

    VariableExpr(Token name) : name(name) {}

    void accept(Visitor& visitor) const override { visitor.visitVariableExpr(*this); }
};

class CallExpr : public Expr {
public:
    std::unique_ptr<Expr> callee;
    Token paren;
    std::vector<std::unique_ptr<Expr>> arguments;

    CallExpr(std::unique_ptr<Expr> callee, Token paren, std::vector<std::unique_ptr<Expr>> arguments)
        : callee(std::move(callee)), paren(paren), arguments(std::move(arguments)) {}

    void accept(Visitor& visitor) const override { visitor.visitCallExpr(*this); }
};

// --- Statements ---
class Stmt {
public:
    virtual ~Stmt() = default;
    virtual void accept(Visitor& visitor) const = 0;
};

class ExpressionStmt : public Stmt {
public:
    std::unique_ptr<Expr> expression;
    
    ExpressionStmt(std::unique_ptr<Expr> expression)
        : expression(std::move(expression)) {}
    
    void accept(Visitor& visitor) const override { visitor.visitExpressionStmt(*this); }
};

class SayHoStmt : public Stmt {
public:
    std::unique_ptr<Expr> expression;
    
    SayHoStmt(std::unique_ptr<Expr> expression)
        : expression(std::move(expression)) {}
    
    void accept(Visitor& visitor) const override { visitor.visitSayHoStmt(*this); }
};

class GiftStmt : public Stmt {
public:
    Token name;
    std::unique_ptr<Expr> initializer;
    
    GiftStmt(Token name, std::unique_ptr<Expr> initializer)
        : name(name), initializer(std::move(initializer)) {}
        
    void accept(Visitor& visitor) const override { visitor.visitGiftStmt(*this); }
};
