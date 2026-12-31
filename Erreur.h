#ifndef ERREUR_H_
#define ERREUR_H_

#include <exception>
#include <string>

class Erreur : public std::exception
{
    std::string message;
public:
    explicit Erreur(const std::string& message) : message(message) {}
    const char* what() const noexcept override { return message.c_str(); }
};

#endif /* ERREUR_H_ */