#pragma once

#include "uin/personne.hpp"
#include <string>

namespace uin {

/// Agent administratif. Classe finale : non conçue pour être dérivée.
class Administratif final : public Personne {
public:
    Administratif(EtatCivil etatCivil, std::string service, std::string fonction);

    [[nodiscard]] const std::string& service() const { return service_; }
    [[nodiscard]] const std::string& fonction() const { return fonction_; }

private:
    std::string service_;
    std::string fonction_;
};

} // namespace uin