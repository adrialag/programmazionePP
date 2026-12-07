#ifndef SCHEDULERS_HPP
#define SCHEDULERS_HPP

#include <iostream>
#include "optimizers.hpp"

// lo scheduler: quale learning rate usare a ogni epoca (Lezione 20)
template <typename ntype>
class Scheduler {
protected:
    ntype current_lr = 0;
    Optimizer<ntype>* optimizer = nullptr;   // non lo possiede: lo crea il main
public:
    virtual ~Scheduler() = default;
    virtual ntype get_lr() const = 0;
    virtual void set_lr(ntype lr) = 0;
    virtual void step(int current_epoch) = 0;   // all'inizio di ogni epoca
};

// il learning rate resta quello iniziale
template <typename ntype>
class fixedScheduler : public Scheduler<ntype> {
    using bc = Scheduler<ntype>;
    using bc::optimizer;
    using bc::current_lr;

public:
    fixedScheduler(Optimizer<ntype>* opt, ntype lr = 0.001) {
        // Task 6, da completare: optimizer e current_lr ricevono opt e lr,
        // e il learning rate dell'ottimizzatore diventa current_lr
        optimizer = opt;
        current_lr = lr;
        optimizer->set_lr(current_lr);

    }
    ntype get_lr() const override { return current_lr; }
    void set_lr(ntype lr) override {
        // Task 6, da completare: come nel costruttore, per il nuovo lr
        current_lr = lr;
    }
    void step(int current_epoch) override {
        std::cout << "Current learning rate is " << current_lr << "\n";
    }
};

#endif
