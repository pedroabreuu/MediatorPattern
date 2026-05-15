#include <iostream>
#include <string>
#include <vector>

class Usuario;

// interface mediator
class ChatMediator {
public:
    virtual ~ChatMediator() = default;
    virtual void mandarMensagem(const std::string& msg, Usuario* usuario) = 0;
    virtual void addUsuario(Usuario* usuario) = 0;
};

class Usuario {
protected:
    ChatMediator* mediator;
    std::string nome;

public:
    Usuario(ChatMediator* mediador, std::string n)
        : mediator(mediador), nome(n) {}

    virtual ~Usuario() = default;

    virtual void send(const std::string& msg) = 0;
    virtual void receber(const std::string& msg) = 0;

    std::string getNome() const {
        return nome;
    }
};

class SalaChat : public ChatMediator {
private:
    std::vector<Usuario*> usuarios;

public:
    void addUsuario(Usuario* usuario) override {
        usuarios.push_back(usuario);
    }

    void mandarMensagem(const std::string& msg, Usuario* usuario) override {
        for (Usuario* u : usuarios) {
            if (u != usuario) {
                u->receber(usuario->getNome() + ": " + msg);
            }
        }
    }
};

class UsuarioChat : public Usuario {
public:
    using Usuario::Usuario;

    void send(const std::string& msg) override {
        std::cout << nome << " enviou: " << msg << "\n";
        mediator->mandarMensagem(msg, this);
    }

    void receber(const std::string& msg) override {
        std::cout << nome << " recebeu: " << msg << "\n";
    }
};

int main() {
    SalaChat mediator;

    UsuarioChat usuario1(&mediator, "Fábio");
    UsuarioChat usuario2(&mediator, "Pedro");
    UsuarioChat usuario3(&mediator, "Ana");
    UsuarioChat usuario4(&mediator, "Luiz");
    UsuarioChat usuario5(&mediator, "Leonardo");

    mediator.addUsuario(&usuario1);
    mediator.addUsuario(&usuario2);
    mediator.addUsuario(&usuario3);
    mediator.addUsuario(&usuario4);
    mediator.addUsuario(&usuario5);

    usuario1.send("Olá pessoal");

    return 0;
}