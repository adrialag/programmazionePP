#include <cmath>
#include <iostream>
#include <memory>
#include "layer.hpp"
#include "randnumgen.hpp"
#include "parametricLayer.hpp"
#include "activation_layers.hpp"
#include "sequential.hpp"
#include "loss.hpp"
#include "optimizers.hpp"
#include "schedulers.hpp"

// Laboratorio 10, Task 3: la rete del Laboratorio 09, con std::make_unique
// da completare: al posto di ogni new, std::make_unique (Lezione 17); togliete // davanti a size()
void prova_rete() {
    Sequential<float> rete;
    //la rete non prende più questi input devo cambiarli lavora con std::unique_ptr
    /*
    rete.add(new DenseLayer<float>(128, 784));
    rete.add(new SigmoidLayer<float>());
    rete.add(new DenseLayer<float>(10, 128, InitType::XAVIER, DistroType::UNIFORM));
    rete.add(new TanhLayer<float>());
    */
    rete.add(std::make_unique<DenseLayer<float>>(128,784));
    rete.add(std::make_unique<SigmoidLayer<float>>());
    rete.add(std::make_unique<DenseLayer<float>>(10, 128, InitType::XAVIER, DistroType::UNIFORM));
    rete.add(std::make_unique<TanhLayer<float>>());
    std::cout << "rete: " << rete.size() << " layer" << std::endl;
    Matrix<float> x = Matrix<float>::Ones(784, 1);
    Matrix<float>& y = rete.forward(x);
    std::cout << "rete: uscita " << y.rows() << " x " << y.cols()
              << ", min " << y.minCoeff() << ", max " << y.maxCoeff() << std::endl;
}

// Laboratorio 10, Task 4: la loss
void prova_loss() {
    Matrix<float> p = Matrix<float>::Zero(3, 1);   // le uscite
    Matrix<float> t = Matrix<float>::Zero(3, 1);   // il bersaglio
    p(0) = 0.8;
    p(1) = 0.1;
    p(2) = 0.3;
    t(0) = 1.0;
    MSELoss<float> mse;
    std::cout << "E = " << mse.forward(p, t)
              << ", gradiente: " << mse.backward(p, t).transpose() << std::endl;
}

// Laboratorio 10, Task 5: l'ottimizzatore
void prova_ottimizzatore() {
    Matrix<float> w = Matrix<float>::Ones(2, 2);   // un parametro
    Matrix<float> g = Matrix<float>::Ones(2, 2);   // il suo gradiente
    SDOptimizer<float> sd(0.1);
    sd.update(w, g);
    std::cout << "w(0,0) = " << w(0, 0) << ", lr = " << sd.get_lr() << std::endl;
}

// Laboratorio 10, Task 6: lo scheduler
void prova_scheduler() {
    SDOptimizer<float> sd(0.1);
    fixedScheduler<float> fisso(&sd, 0.05);
    fisso.step(0);
    std::cout << "lr dell'ottimizzatore: " << sd.get_lr() << std::endl;
}

// Laboratorio 10, Task 7: le tre strategie, usate attraverso le classi base
void addestra(Matrix<float>& p, const Matrix<float>& t, Loss<float>* loss,
              Optimizer<float>* opt, Scheduler<float>* sch, int epoche) {
    // da completare: per ogni epoca e, da 0 a epoche - 1, chiamate lo step dello scheduler,
    // sch->step(e); poi aggiornate p con il gradiente della loss e stampate "epoca e: E = ..."
    for(int e=0; e<epoche; e++){
        sch->step(e);
        const Matrix<float>& grad = loss->backward(p, t);
        opt->update(p, grad);
        float E = loss->forward(p, t);
        std::cout << "epoca " << e << " E = " << E << std::endl;
    }
}

void prova_strategie() {
    Matrix<float> p = Matrix<float>::Zero(3, 1);   // i parametri da imparare
    Matrix<float> t = Matrix<float>::Zero(3, 1);
    t(0) = 1.0;
    MSELoss<float> mse;
    SDOptimizer<float> sd;
    fixedScheduler<float> fisso(&sd, 0.1);
    addestra(p, t, &mse, &sd, &fisso, 3);
}

// Laboratorio 10, Task 8 (facoltativo): quante epoche servono per arrivare a E < 1e-6
int epoche_necessarie(float eta) {
    // da completare: dichiarate p e t, 3 x 1, come in prova_strategie (p a zero, t = (1, 0, 0));
    // finche' E >= 1e-6, e al massimo 100 volte, aggiornate p con la discesa del gradiente
    // di passo eta; restituite il numero di aggiornamenti
    return 0;
}

void prova_convergenza() {
    for (float eta : {0.1f, 0.2f, 0.3f, 0.4f}) {
        // la previsione: E_n = (1 - 2 eta)^(2n) < 1e-6
        double previste = std::ceil(std::log(1e-6) / (2 * std::log(std::fabs(1 - 2 * eta))));
        std::cout << "eta = " << eta << ": " << epoche_necessarie(eta)
                  << " epoche, previste " << previste << std::endl;
    }
}

int main() {
    rng.seed(42);
    prova_rete();                // Task 3
    prova_loss();             // Task 4
    prova_ottimizzatore();    // Task 5
    prova_scheduler();        // Task 6
    prova_strategie();        // Task 7
    // prova_convergenza();      // Task 8 (facoltativo)
    return 0;
}
