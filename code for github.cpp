// code for github.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>

struct PrintVisitor : Visitor
{
    void visitNumber(Number const* number) override
    {
        std::cout << number->get_value();
    }

    void visitBinaryOperation(BinaryOperation const* bop) override
    {
        bool need_left_paren = false;
        bool need_right_paren = false;

        char op = bop->get_op();
        int current_priority = (op == '+' || op == '-') ? 1 : 2;

        
        if (auto left_bop = dynamic_cast<BinaryOperation const*>(bop->get_left())) {
            char left_op = left_bop->get_op();
            int left_priority = (left_op == '+' || left_op == '-') ? 1 : 2;
            if (left_priority < current_priority) {
                need_left_paren = true;
            }
        }

        
        if (auto right_bop = dynamic_cast<BinaryOperation const*>(bop->get_right())) {
            char right_op = right_bop->get_op();
            int right_priority = (right_op == '+' || right_op == '-') ? 1 : 2;
            if (right_priority < current_priority ||
                (right_priority == current_priority && (op == '-' || op == '/'))) {
                need_right_paren = true;
            }
        }

        
        if (need_left_paren) {
            std::cout << "(";
            bop->get_left()->visit(this);
            std::cout << ")";
        }
        else {
            bop->get_left()->visit(this);
        }

        
        std::cout << op;

        
        if (need_right_paren) {
            std::cout << "(";
            bop->get_right()->visit(this);
            std::cout << ")";
        }
        else {
            bop->get_right()->visit(this);
        }
    }
};
