#ifndef OPTIMIZERS_HPP
#define OPTIMIZERS_HPP

#include "eigen_wrap.hpp"

// l'ottimizzatore: come si aggiornano i parametri (Lezione 20)
template <typename ntype>
class Optimizer {
public:
    virtual ~Optimizer() = default;
    virtual void step() {}             // dopo l'aggiornamento di tutti i layer (Laboratorio 13)
    virtual void set_lr(ntype new_lr) = 0;
    virtual ntype get_lr() = 0;
    // aggiorna un parametro, dato il suo gradiente
    virtual void update(Matrix<ntype>& param, const Matrix<ntype>& grad) = 0;
};

// la discesa del gradiente con passo fisso: param -= lr * grad
template <typename ntype>
class SDOptimizer : public Optimizer<ntype> {
    ntype lr;

public:
    SDOptimizer(ntype learning_rate = 0.01) : lr(learning_rate) {}
    // Task 5, da completare: set_lr assegna new_lr a lr, get_lr restituisce lr,
    // update fa un passo di discesa del gradiente su param
    void set_lr(ntype new_lr) override {lr = new_lr;}
    ntype get_lr() override { return lr; }
    void update(Matrix<ntype>& param, const Matrix<ntype>& grad) override {
        param -= lr * grad;
    }
};

#endif
