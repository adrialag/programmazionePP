#ifndef SEQUENTIAL_HPP
#define SEQUENTIAL_HPP

#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "layer.hpp"
#include "parametricLayer.hpp"
#include "activation_layers.hpp"

// la rete: una sequenza di layer, di cui e' proprietaria; anche lei e' un Layer
template <typename ntype>
class Sequential : public Layer<ntype> {
protected:
    std::vector<std::unique_ptr<Layer<ntype>>> layers;   // i layer, posseduti dalla rete

    // Factory Method (Laboratorio 11): dal nome letto nel file, il layer giusto
    // Task 4, da completare: secondo type ("DenseLayer", "SigmoidLayer" o "TanhLayer")
    // restituisce quello che restituisce il create_from_stream della classe, con lo
    // stesso is; per un altro nome lancia un std::runtime_error con il messaggio
    // msg + ": tipo di layer sconosciuto: '" + type + "'"
    Layer<ntype>* create_layer(std::istream& is, const std::string& type,
                               const std::string& msg) {
        return nullptr;
    }

public:
    Sequential() = default;

    void clear() { layers.clear(); }                // ogni std::unique_ptr distrugge il suo layer
    size_t size() const { return layers.size(); }   // il numero di layer
    std::string get_type() const override { return "Sequential"; }   // Task 3, da completare: il nome

    // la rete diventa proprietaria del layer, che le viene ceduto
    void add(std::unique_ptr<Layer<ntype>> layer) {
        if (layer == nullptr)
            throw std::invalid_argument("[Sequential] il layer da aggiungere e' nullo");
        layers.push_back(std::move(layer));
    }

    // l'uscita di ogni layer e' l'ingresso del successivo, senza copie
    Matrix<ntype>& forward(const Matrix<ntype>& input) override {
        if (layers.size() == 0)
            throw std::runtime_error("[Sequential] la rete non ha layer");
        const Matrix<ntype>* ingresso = &input;   // l'ingresso del prossimo layer
        Matrix<ntype>* uscita = nullptr;          // l'uscita dell'ultimo layer
        for (auto& l : layers) {                  // per riferimento: un unique_ptr non si copia
            uscita = &l->forward(*ingresso);
            ingresso = uscita;
        }
        return *uscita;
    }

    // salvataggio (Laboratorio 11): per ogni layer il nome, la configurazione e i pesi
    void save_model(const std::string& filename) const {
        std::ofstream os(filename);
        if (!os.is_open())
            throw std::runtime_error("[Sequential] impossibile aprire '" + filename +
                "'. Attenzione: il percorso e' relativo alla cartella da cui si lancia "
                "l'eseguibile, non a quella del sorgente.");
        // Task 3, da completare: 17 cifre significative (Lezione 11); per ogni layer il
        // nome, dato da get_type, e un a capo, poi save_config e save_weights; alla fine
        // su std::cout "[Sequential] modello salvato in '", il nome del file, "'" e un a capo
        os.precision(17);
        for(const auto& l : layers){
            os << l->get_type() << "\n";
            l->save_config(os);
            l->save_weights(os);
        }
        std::cout << "[Sequential] modello salvato in '" << filename << "'\n";
    }

    // caricamento: la rete si ricostruisce da sola, layer per layer
    void load_model(const std::string& filename) {
        std::ifstream is(filename);
        if (!is.is_open())
            throw std::runtime_error("[Sequential] impossibile aprire '" + filename +
                "'. Attenzione: il percorso e' relativo alla cartella da cui si lancia "
                "l'eseguibile, non a quella del sorgente.");
        clear();   // via un eventuale modello precedente
        std::string type;
        while (is >> type) {   // un nome per layer, fino alla fine del file
            // Task 5, da completare (i messaggi delle eccezioni sono nella slide seguente):
            // 1. create_layer(is, type, "[load_model] " + filename): il risultato va subito
            //    in un std::unique_ptr<Layer<ntype>> l, con il costruttore da un puntatore;
            // 2. if (!is): configurazione illeggibile, lanciate un std::runtime_error;
            // 3. l->load_weights(is); if (!is): pesi illeggibili, lanciate un std::runtime_error;
            // 4. add(std::move(l)): la rete diventa proprietaria del layer.
        }
        // Task 5, da completare: if (!is.eof()), file corrotto: lanciate un std::runtime_error;
        // alla fine su std::cout "[Sequential] modello caricato da '", il nome del file e "'".
    }

    // per guardare dentro la rete senza prenderne i layer
    const std::vector<std::unique_ptr<Layer<ntype>>>& get_layers() const { return layers; }
    // at(): un indice sbagliato lancia std::out_of_range (Lezione 18)
    Layer<ntype>* get_layer(int i) const { return layers.at(i).get(); }
};

#endif
