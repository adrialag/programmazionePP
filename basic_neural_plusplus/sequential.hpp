#ifndef SEQUENTIAL_HPP
#define SEQUENTIAL_HPP

#include <cstddef>
#include <stdexcept>
#include <vector>
#include <memory>
#include "layer.hpp"

// la rete: una sequenza di layer, di cui e' proprietaria; anche lei e' un Layer
// Task 2, da completare: la rete tiene i layer in std::unique_ptr (Lezione 17).
// - FATTO includete <memory>;
// - FATTO layers diventa un std::vector di std::unique_ptr<Layer<ntype>>;
// - FATTO togliete il distruttore e le due righe con = delete, e scrivete Sequential() = default;
// - FATTO due metodi nuovi: clear() svuota la rete, size() restituisce il numero di layer;
// - add riceve un std::unique_ptr<Layer<ntype>> e lo cede al vettore con std::move;
//   se il layer e' nullptr, prima lancia un std::invalid_argument
//   con il messaggio "[Sequential] il layer da aggiungere e' nullo";
// - nel forward, il for scorre i layer per riferimento
template <typename ntype>
class Sequential : public Layer<ntype> {
private:
    //std::vector<Layer<ntype>*> layers;   // i layer, creati con new
    //il layer diventa uno std::vector di unique_ptr
    std::vector<std::unique_ptr<Layer<ntype>>> layers;
public:
    Sequential() = default;
    //Posso eliminare il distruttore una volta che uso unique_ptr gestisce tutto lui
    /*
    ~Sequential() {
        for (Layer<ntype>* l : layers) {
            delete l;
        }
    }
    Sequential(const Sequential&) = delete;              // copia vietata
    Sequential& operator=(const Sequential&) = delete;   // assegnamento vietato
    */
    //devo creare due nuovi metodi clear() per pulire la rete e size() restituisce numero di layer
    int size() {return layers.size();}
    void clear() {layers.clear();}

    //devo modificare la funzione add perchè ora lavoro con unique_ptr
    void add(std::unique_ptr<Layer<ntype>> layer) { 
        if(layer == nullptr){
            throw std::invalid_argument("[Sequential] il layer da aggiungere è nullo");
        }
        layers.push_back(std::move(layer)); 
    }

    // l'uscita di ogni layer e' l'ingresso del successivo, senza copie
    Matrix<ntype>& forward(const Matrix<ntype>& input) override {
        if (layers.size() == 0)
            throw std::runtime_error("[Sequential] la rete non ha layer");
        const Matrix<ntype>* ingresso = &input;   // l'ingresso del prossimo layer
        Matrix<ntype>* uscita = nullptr;          // l'uscita dell'ultimo layer
        //passare per riferimento vuol dire che non viene dato proprio il valora ma una sua copia
        //sarebbe il classico passare in maniera deferenziata
        for (auto& l : layers) {
            uscita = &l->forward(*ingresso);
            ingresso = uscita;
        }
        return *uscita;
    }
};

#endif
