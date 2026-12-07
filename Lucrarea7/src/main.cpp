#include <iostream>
#include <cstring>
#include <vector>
#include <utility>

// 1. NAMESPACE PENTRU INTERFETE
namespace Firma {
    namespace Interfete {

        // Interfata: contine doar functii pur virtuale si destructor virtual
        class IEvaluabil {
        public:
            virtual double calculeazaBonus() const = 0;
            virtual std::string getNivelPerformanta() const = 0;
            virtual ~IEvaluabil() = default;
        };

    } // namespace Interfete

    // 2. NAMESPACE PENTRU IERARHIA DE PERSONAL
    namespace Personal {

        // Clasa de baza abstracta
        class Angajat : public Interfete::IEvaluabil {
        protected:
            char* nume; // Alocat dinamic pentru a demonstra Copy & Move Assignment
            double salariuBaza;
            int id;

        private:
            // Metoda ajutatoare pentru copierea sirului de caractere
            void copiazaNume(const char* sursa) {
                if (sursa != nullptr) {
                    nume = new char[std::strlen(sursa) + 1];
                    std::strcpy(nume, sursa);
                } else {
                    nume = new char[1];
                    nume[0] = '\0';
                }
            }

        public:
            // Constructor parametrizat
            Angajat(int id, const char* nume, double salariuBaza)
                : id(id), salariuBaza(salariuBaza) {
                copiazaNume(nume);
            }

            // Copy Constructor
            Angajat(const Angajat& other)
                : id(other.id), salariuBaza(other.salariuBaza) {
                copiazaNume(other.nume);
            }

            // Move Constructor
            Angajat(Angajat&& other) noexcept
                : nume(other.nume), salariuBaza(other.salariuBaza), id(other.id) {
                other.nume = nullptr;
                other.salariuBaza = 0.0;
                other.id = 0;
            }

            // ----------------------------------------------------------------
            // COPY ASSIGNMENT OPERATOR (Obligatoriu conform cerintei)
            // ----------------------------------------------------------------
            Angajat& operator=(const Angajat& other) {
                std::cout << "[DEBUG] Angajat::operator= (Copy Assignment)\n";
                if (this == &other) {
                    return *this; // Protectie la auto-atribuire (a = a)
                }

                delete[] nume; // Eliberam resursa veche
                id = other.id;
                salariuBaza = other.salariuBaza;
                copiazaNume(other.nume);

                return *this;
            }

            // ----------------------------------------------------------------
            // MOVE ASSIGNMENT OPERATOR
            // ----------------------------------------------------------------
            Angajat& operator=(Angajat&& other) noexcept {
                std::cout << "[DEBUG] Angajat::operator= (Move Assignment)\n";
                if (this == &other) {
                    return *this; // Protectie la auto-atribuire (a = std::move(a))
                }

                delete[] nume; // Eliberam resursa veche

                // Preluam resursele din obiectul temporar
                nume = other.nume;
                id = other.id;
                salariuBaza = other.salariuBaza;

                // Lasam obiectul sursa intr-o stare valida, sigura pentru destructor
                other.nume = nullptr;
                other.id = 0;
                other.salariuBaza = 0.0;

                return *this;
            }

            // Destructor virtual (esential pentru stergerea polimorfica)
            virtual ~Angajat() {
                delete[] nume;
            }

            // Functie pur virtuala -> face clasa Angajat abstracta
            virtual double calculeazaSalariuTotal() const = 0;

            // Functie virtuala cu implementare implicita (suprascrisa in subclase)
            virtual void afiseazaDetalii(std::ostream& out) const {
                out << "ID: " << id
                    << " | Nume: " << (nume ? nume : "N/A")
                    << " | Salariu Baza: " << salariuBaza << " RON";
            }

            // Supraincarcare operator+ (aduna salariile totale a doi angajati)
            double operator+(const Angajat& other) const {
                return this->calculeazaSalariuTotal() + other.calculeazaSalariuTotal();
            }

            // Supraincarcare operator<<
            friend std::ostream& operator<<(std::ostream& out, const Angajat& a) {
                a.afiseazaDetalii(out);
                return out;
            }
        };

        // SUBCLASA 1: Programator
        class Programator : public Angajat {
        private:
            std::string limbajPrincipal;
            int oreSuplimentare;

        public:
            Programator(int id, const char* nume, double salariuBaza,
                        const std::string& limbaj, int oreSuplimentare)
                : Angajat(id, nume, salariuBaza),
                  limbajPrincipal(limbaj),
                  oreSuplimentare(oreSuplimentare) {}

            // Copy Constructor
            Programator(const Programator& other)
                : Angajat(other),
                  limbajPrincipal(other.limbajPrincipal),
                  oreSuplimentare(other.oreSuplimentare) {}

            // Move Constructor
            Programator(Programator&& other) noexcept
                : Angajat(std::move(other)),
                  limbajPrincipal(std::move(other.limbajPrincipal)),
                  oreSuplimentare(other.oreSuplimentare) {
                other.oreSuplimentare = 0;
            }

            // Copy Assignment Operator
            Programator& operator=(const Programator& other) {
                if (this != &other) {
                    Angajat::operator=(other); // Apelam operatorul clasei de baza
                    limbajPrincipal = other.limbajPrincipal;
                    oreSuplimentare = other.oreSuplimentare;
                }
                return *this;
            }

            // Move Assignment Operator
            Programator& operator=(Programator&& other) noexcept {
                if (this != &other) {
                    Angajat::operator=(std::move(other)); // Mutam partea de baza
                    limbajPrincipal = std::move(other.limbajPrincipal);
                    oreSuplimentare = other.oreSuplimentare;
                    other.oreSuplimentare = 0;
                }
                return *this;
            }

            // Implementare metode din interfata IEvaluabil
            double calculeazaBonus() const override {
                return oreSuplimentare * 120.0; // 120 RON / ora suplimentara
            }

            std::string getNivelPerformanta() const override {
                return (oreSuplimentare >= 10) ? "Excelent" : "Standard";
            }

            // Implementare metoda pur virtuala din Angajat
            double calculeazaSalariuTotal() const override {
                return salariuBaza + calculeazaBonus();
            }

            // Suprascriere functie virtuala de afisare
            void afiseazaDetalii(std::ostream& out) const override {
                out << "[Programator] ";
                Angajat::afiseazaDetalii(out);
                out << " | Limbaj: " << limbajPrincipal
                    << " | Bonus: " << calculeazaBonus() << " RON"
                    << " | Total: " << calculeazaSalariuTotal() << " RON"
                    << " | Evaluare: " << getNivelPerformanta();
            }
        };

        // SUBCLASA 2: Manager
        class Manager : public Angajat {
        private:
            int dimensiuneEchipa;
            double bugetProiect;

        public:
            Manager(int id, const char* nume, double salariuBaza,
                    int dimensiuneEchipa, double bugetProiect)
                : Angajat(id, nume, salariuBaza),
                  dimensiuneEchipa(dimensiuneEchipa),
                  bugetProiect(bugetProiect) {}

            // Copy Constructor
            Manager(const Manager& other)
                : Angajat(other),
                  dimensiuneEchipa(other.dimensiuneEchipa),
                  bugetProiect(other.bugetProiect) {}

            // Move Constructor
            Manager(Manager&& other) noexcept
                : Angajat(std::move(other)),
                  dimensiuneEchipa(other.dimensiuneEchipa),
                  bugetProiect(other.bugetProiect) {
                other.dimensiuneEchipa = 0;
                other.bugetProiect = 0.0;
            }

            // Copy Assignment Operator
            Manager& operator=(const Manager& other) {
                if (this != &other) {
                    Angajat::operator=(other);
                    dimensiuneEchipa = other.dimensiuneEchipa;
                    bugetProiect = other.bugetProiect;
                }
                return *this;
            }

            // Move Assignment Operator
            Manager& operator=(Manager&& other) noexcept {
                if (this != &other) {
                    Angajat::operator=(std::move(other));
                    dimensiuneEchipa = other.dimensiuneEchipa;
                    bugetProiect = other.bugetProiect;
                    other.dimensiuneEchipa = 0;
                    other.bugetProiect = 0.0;
                }
                return *this;
            }

            // Implementare metode din interfata IEvaluabil
            double calculeazaBonus() const override {
                return (dimensiuneEchipa * 250.0) + (bugetProiect * 0.01);
            }

            std::string getNivelPerformanta() const override {
                return (bugetProiect > 100000.0) ? "Top Leadership" : "Solid";
            }

            // Implementare metoda pur virtuala din Angajat
            double calculeazaSalariuTotal() const override {
                return salariuBaza + calculeazaBonus();
            }

            // Suprascriere functie virtuala de afisare
            void afiseazaDetalii(std::ostream& out) const override {
                out << "[Manager]     ";
                Angajat::afiseazaDetalii(out);
                out << " | Echipa: " << dimensiuneEchipa << " pers."
                    << " | Bonus: " << calculeazaBonus() << " RON"
                    << " | Total: " << calculeazaSalariuTotal() << " RON"
                    << " | Evaluare: " << getNivelPerformanta();
            }
        };

    } // namespace Personal

    // 3. NAMESPACE PENTRU LOGICA DE BUSINESS A COMPANIEI
    namespace Core {

        class Companie {
        private:
            std::string numeCompanie;
            std::vector<Personal::Angajat*> registruAngajati;

        public:
            explicit Companie(const std::string& nume) : numeCompanie(nume) {}

            // Supraincarcare operator+= pentru adaugarea unui angajat in companie
            Companie& operator+=(Personal::Angajat* angajat) {
                if (angajat != nullptr) {
                    registruAngajati.push_back(angajat);
                }
                return *this;
            }

            void afiseazaStatPlata() const {
                std::cout << "\n=== STAT DE PLATA: " << numeCompanie << " ===\n";
                double bugetTotal = 0.0;
                for (const auto* angajat : registruAngajati) {
                    // Polimorfism la executie prin operator<< si metode virtuale
                    std::cout << *angajat << "\n";
                    bugetTotal += angajat->calculeazaSalariuTotal();
                }
                std::cout << "Total fond salarii: " << bugetTotal << " RON\n";
                std::cout << "==========================================\n\n";
            }
        };

    } // namespace Core
} // namespace Firma

// FUNCTIA MAIN

int main() {
    // Utilizarea namespace-urilor
    using Firma::Personal::Programator;
    using Firma::Personal::Manager;
    using Firma::Core::Companie;

    // 1. Instantierea obiectelor din subclase
    Programator dev1(101, "Andrei Popescu", 8500.0, "C++", 12);
    Programator dev2(102, "Elena Ionescu", 7800.0, "Python", 5);
    Manager mgr1(201, "Mihai Georgescu", 12000.0, 8, 150000.0);

    // 2. Demonstrarea operatorului += si a polimorfismului in clasa Companie
    Companie techCorp("TechVision SRL");
    techCorp += &dev1;
    techCorp += &dev2;
    techCorp += &mgr1;

    techCorp.afiseazaStatPlata();

    // 3. Demonstrarea operatorului + supraincarcat
    double costEchipaMica = dev1 + mgr1;
    std::cout << "Cost salarial combinat (dev1 + mgr1): " << costEchipaMica << " RON\n\n";

    // 4. Demonstrarea Copy Assignment Operator (=)
    std::cout << "--- Testare Copy Assignment ---\n";
    Programator devCopie(999, "Temp", 1000.0, "Java", 0);
    devCopie = dev1; // Apeleaza Programator::operator=(const Programator&)
    std::cout << "Obiect copiat: " << devCopie << "\n\n";

    // 5. Demonstrarea Move Assignment Operator (=)
    std::cout << "--- Testare Move Assignment ---\n";
    Programator devMutat(888, "AltTemp", 1000.0, "Rust", 0);
    devMutat = std::move(dev2); // Apeleaza Programator::operator=(Programator&&)
    std::cout << "Obiect destinatie dupa move: " << devMutat << "\n";
    std::cout << "Obiect sursa dupa move:      " << dev2 << "\n";

    return 0;
}