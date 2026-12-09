#include "uin/administratif.hpp"
#include "uin/enseignant.hpp"
#include "uin/etudiant.hpp"
#include <print>

void afficherSignataire(std::string_view role, const uin::Personne& personne)
{
    // Attention : ici, c'est Personne::nomComplet() qui est appelée
    std::println("{:<26} {}", role, personne.nomComplet());
}

int main()
{
    const uin::Etudiant etudiant{{"UIN-2026-001", "Konaté", "Yassine"}};
    
    const uin::Enseignant responsable{
        uin::EtatCivil{.nom = "Garba", .prenom = "Ibrahim"}, 
        uin::Grade::MaitreAssistant, 
        "Informatique"
    };
    
    const uin::Administratif agent{
        uin::EtatCivil{.nom = "Souley", .prenom = "Aïcha"}, 
        "Scolarité", 
        "Chef de service"
    };

    std::println("--- Test de l'héritage ---");
    std::println("Étudiant : {}", etudiant.nomComplet());
    std::println("Enseignant (direct) : {}", responsable.nomComplet()); // Affiche "Dr Ibrahim Garba"
    std::println("Agent (direct) : {}", agent.nomComplet());

    std::println("\n--- Test du signataire (masquage) ---");
    afficherSignataire("Visa du responsable :", responsable); // Va afficher "Ibrahim Garba" SANS le "Dr" (c'est le problème du 12.20.8)
    afficherSignataire("Établi par :", agent);
    
    return 0;
}