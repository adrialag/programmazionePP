#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include "randnumgen.hpp"
#include "parametricLayer.hpp"
#include "activation_layers.hpp"
#include "sequential.hpp"

// la rete dei Laboratori 09 e 10
void costruisci_rete(Sequential<float>& rete) {
    rete.add(std::make_unique<DenseLayer<float>>(128, 784));
    rete.add(std::make_unique<SigmoidLayer<float>>());
    rete.add(std::make_unique<DenseLayer<float>>(10, 128, InitType::XAVIER, DistroType::UNIFORM));
    rete.add(std::make_unique<TanhLayer<float>>());
}

// Laboratorio 11, Task 2: un DenseLayer scritto su std::cout
void prova_layer() {
    rng.seed(42);
    DenseLayer<float> d(2, 3);
    std::cout << d.get_type() << "\n";
    d.save_config(std::cout);
    d.save_weights(std::cout);
}

// Laboratorio 11, Task 3: la rete scritta in un file
void prova_salvataggio() {
    rng.seed(42);
    Sequential<float> rete;
    costruisci_rete(rete);
    rete.save_model("modello.txt");
}

// Laboratorio 11, Task 4: un layer creato dalla sua configurazione
void prova_fabbrica() {
    std::stringstream ss("3 5");
    std::unique_ptr<Layer<float>> l(DenseLayer<float>::create_from_stream(ss));
    if (l == nullptr) {   // create_from_stream non ha ancora un corpo
        std::cout << "create_from_stream ha restituito nullptr\n";
        return;
    }
    std::cout << l->get_type() << ", configurazione: ";
    l->save_config(std::cout);
}

// Laboratorio 11, Task 5: salvare, ricaricare, confrontare
void prova_ricarica() {
    rng.seed(42);
    Sequential<float> rete;
    costruisci_rete(rete);
    Matrix<float> x = Matrix<float>::Ones(784, 1);
    Matrix<float> y1 = rete.forward(x);
    rete.save_model("modello.txt");

    Sequential<float> ricaricata;   // vuota: l'architettura la legge dal file
    ricaricata.load_model("modello.txt");
    std::cout << "layer ricaricati:";
    for (size_t i = 0; i < ricaricata.size(); i++)
        std::cout << " " << ricaricata.get_layer(i)->get_type();
    Matrix<float> y2 = ricaricata.forward(x);
    std::cout << "\nscarto massimo: " << (y1 - y2).cwiseAbs().maxCoeff() << std::endl;
}

// Laboratorio 11, Task 6 (facoltativo): la rete scritta con le cifre scelte
void salva_con_cifre(const Sequential<float>& rete, const std::string& nome, int cifre) {
    // da completare: come save_model, ma con le cifre date e senza il messaggio, cioe'
    // std::ofstream os(nome), os.precision(cifre) e, per ogni layer, il nome dato da
    // get_type() e un a capo, poi save_config(os) e save_weights(os).
    // I layer si scorrono in uno di questi due modi:
    // - for (const auto& l : rete.get_layers()), poi l->get_type() e cosi' via; per mettere
    //   il vettore in una variabile, const auto& ls = rete.get_layers(): con auto ls, senza
    //   &, il vettore si copierebbe, e un std::unique_ptr non si copia;
    // - for (size_t i = 0; i < rete.size(); i++), poi rete.get_layer(i)->get_type() e cosi'
    //   via, come in prova_ricarica; con int i, -Wall avverte del confronto fra int e size_t.
}

void prova_cifre() {
    rng.seed(42);
    Sequential<float> rete;
    costruisci_rete(rete);
    Matrix<float> x = Matrix<float>::Ones(784, 1);
    Matrix<float> y1 = rete.forward(x);
    for (int cifre : {6, 7, 8, 9}) {
        salva_con_cifre(rete, "cifre.txt", cifre);
        Sequential<float> ricaricata;
        ricaricata.load_model("cifre.txt");
        std::cout << cifre << " cifre: scarto "
                  << (y1 - ricaricata.forward(x)).cwiseAbs().maxCoeff() << std::endl;
    }
}

int main() {
    try {
        prova_layer();         // Task 2
        prova_salvataggio();   // Task 3
        // prova_fabbrica();      // Task 4
        // prova_ricarica();      // Task 5
        // prova_cifre();         // Task 6 (facoltativo)
    } catch (const std::exception& e) {
        std::cerr << "Errore: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
