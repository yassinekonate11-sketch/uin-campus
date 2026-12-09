#pragma once

#include "uin/note.hpp"
#include "uin/personne.hpp"
#include "uin/regles.hpp"
#include "uin/ue.hpp"

#include <initializer_list>
#include <string>
#include <vector>

namespace uin {

/// Identité civile d'un étudiant.
struct Identite {
    std::string matricule;
    std::string nom;
    std::string prenom;
};

struct ResultatUE {
    UE ue;
    Note note;
};

/// Étudiant inscrit à l'UIN (hérite de Personne).
class Etudiant : public Personne {
public:
    explicit Etudiant(Identite identite);
    Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

    [[nodiscard]] const std::string& matricule() const { return matricule_; }
    
    // nom(), prenom(), nomComplet() sont hérités de Personne !

    void enregistrerResultat(const UE& ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
    [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }

    [[nodiscard]] double moyenne() const;
    [[nodiscard]] int creditsObtenus() const;
    [[nodiscard]] int creditsInscrits() const;
    [[nodiscard]] Mention mention() const;

private:
    std::string matricule_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin