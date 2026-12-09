#include "uin/personne.hpp"
#include "uin/etudiant.hpp"
#include "uin/enseignant.hpp"
#include "uin/administratif.hpp"
#include "uin/evaluation.hpp"
#include "uin/version.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <print>
#include <vector>

namespace {

void afficherAnnuaire(const std::vector<std::unique_ptr<uin::Personne>>& personnes)
{
    std::println("\n--- Annuaire de l'UIN ---");
    for (const auto& p : personnes) {
        std::println("[{:<20}] {}", p->statut(), p->nomComplet());
    }
}

} // namespace

int main()
{
    std::println("UIN-Campus {} - Test du Polymorphisme\n", uin::version());

    std::vector<std::unique_ptr<uin::Personne>> personnes;
    
    personnes.push_back(std::make_unique<uin::Etudiant>(
        uin::Identite{"UIN-2026-001", "Konaté", "Yassine"}));
        
    personnes.push_back(std::make_unique<uin::Enseignant>(
        uin::EtatCivil{"Garba", "Ibrahim"}, uin::Grade::MaitreAssistant, "Informatique"));
        
    personnes.push_back(std::make_unique<uin::Administratif>(
        uin::EtatCivil{"Souley", "Aïcha"}, "Scolarité", "Chef de service"));

    afficherAnnuaire(personnes);

    std::println("\n--- Modes d'évaluation ---");
    
    const uin::ExamenSeul examen;
    const uin::ControleContinuEtExamen ccExamen{0.4};
    const uin::MoyenneDesDevoirs devoirs{3};

    const uin::Note note1{12.0};
    const uin::Note note2{16.0};
    const uin::Note note3{15.0};

    std::array<uin::Note, 1> notesExamen{note1};
    std::array<uin::Note, 2> notesCC{note1, note2};
    std::array<uin::Note, 3> notesDevoirs{note1, note2, note3};

    std::println("{} : {:.2f}", examen.description(), examen.noteFinale(notesExamen).valeur());
    std::println("{} : {:.2f}", ccExamen.description(), ccExamen.noteFinale(notesCC).valeur());
    std::println("{} : {:.2f}", devoirs.description(), devoirs.noteFinale(notesDevoirs).valeur());

    return 0;
}