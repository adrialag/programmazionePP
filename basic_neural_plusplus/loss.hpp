#ifndef LOSS_HPP
#define LOSS_HPP

#include "eigen_wrap.hpp"

// la loss: quanto le uscite della rete sono lontane dal bersaglio (Lezione 03)
template <typename ntype>
class Loss {
public:
    virtual ~Loss() = default;
    // l'errore, un numero
    virtual ntype forward(const Matrix<ntype>& predictions,
                          const Matrix<ntype>& targets) = 0;
    // il gradiente dell'errore rispetto alle uscite, in un attributo
    virtual const Matrix<ntype>& backward(const Matrix<ntype>& predictions,
                                          const Matrix<ntype>& targets) = 0;
};

// E = somma dei (p - t)^2 sulle uscite; il gradiente e' 2 (p - t)
template <typename ntype>
class MSELoss : public Loss<ntype> {
    Matrix<ntype> d_loss;   // il gradiente, calcolato da backward

public:
    ntype forward(const Matrix<ntype>& predictions,
                  const Matrix<ntype>& targets) override {
        // Task 4, da completare: la somma dei quadrati degli elementi di predictions - targets
        ntype outputs = (predictions.array() - targets.array()).array().square().sum(); 
        return outputs;
    }
    const Matrix<ntype>& backward(const Matrix<ntype>& predictions,
                                  const Matrix<ntype>& targets) override {
        // Task 4, da completare: in d_loss, 2 per (predictions - targets)
        d_loss = 2 * (predictions.array() - targets.array());
        return d_loss;
    }
};

#endif
