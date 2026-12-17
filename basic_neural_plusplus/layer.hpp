#ifndef LAYER_HPP
#define LAYER_HPP

#include <iostream>
#include <string>
#include "eigen_wrap.hpp"

// come inizializzare i pesi (Laboratorio 08)
enum class InitType   { HE, XAVIER };
enum class DistroType { UNIFORM, GAUSSIAN };

// la classe base astratta di tutti i layer, ora un template
template <typename ntype>
class Layer {
protected:
    Matrix<ntype> outputs;   // l'uscita dell'ultimo forward

public:
    virtual ~Layer() {}
    virtual Matrix<ntype>& forward(const Matrix<ntype>& input) = 0;

    // salvataggio e caricamento (Laboratorio 11): il nome, gli argomenti del
    // costruttore e i pesi; il default non scrive e non legge niente
    virtual std::string get_type() const = 0;
    virtual void save_config(std::ostream& os) const {}
    virtual void save_weights(std::ostream& os) const {}
    virtual void load_weights(std::istream& is) {}
};

#endif
