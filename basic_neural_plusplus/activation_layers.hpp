#ifndef ACTIVATION_LAYERS_HPP
#define ACTIVATION_LAYERS_HPP

#include <iostream>
#include <string>
#include "layer.hpp"

// la classe base delle attivazioni, per ora vuota (Laboratorio 08)
template <typename ntype>
class ActivationLayer : public Layer<ntype> {
};

template <typename ntype>
class SigmoidLayer : public ActivationLayer<ntype> {
    using bc = ActivationLayer<ntype>;
    using bc::outputs;

public:
    // Task 3, da completare: get_type restituisce il nome della classe; save_config
    // scrive solo un a capo, perche' il costruttore non ha argomenti
    std::string get_type() const override { return "SigmoidLayer"; }
    void save_config(std::ostream& os) const override {os << "\n";}
    // Task 4, da completare: restituisce l'indirizzo di un SigmoidLayer nuovo, creato con new
    static SigmoidLayer<ntype>* create_from_stream(std::istream& is) { return nullptr; }

    // sigma(z) = 1 / (1 + exp(-z)), elemento per elemento
    Matrix<ntype>& forward(const Matrix<ntype>& input) override {
        const ntype uno = static_cast<ntype>(1.0);
        outputs = uno / (uno + (-input.array()).exp());
        return outputs;
    }
};

template <typename ntype>
class TanhLayer : public ActivationLayer<ntype> {
    using bc = ActivationLayer<ntype>;
    using bc::outputs;

public:
    // Task 3, da completare: get_type restituisce il nome della classe; save_config
    // scrive solo un a capo, perche' il costruttore non ha argomenti
    std::string get_type() const override { return "TanhLayer"; }
    void save_config(std::ostream& os) const override {os << "\n";}
    // Task 4, da completare: restituisce l'indirizzo di un TanhLayer nuovo, creato con new
    static TanhLayer<ntype>* create_from_stream(std::istream& is) { return nullptr; }

    // tanh(z), elemento per elemento
    Matrix<ntype>& forward(const Matrix<ntype>& input) override {
        outputs = input.array().tanh();
        return outputs;
    }
};

#endif
