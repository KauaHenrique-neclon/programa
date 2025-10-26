#include <nana/gui.hpp>
#include <nana/gui/widgets/button.hpp>
#include <nana/gui/widgets/label.hpp>
#include <nana/gui/widgets/textbox.hpp>
#include <nana/gui/widgets/panel.hpp>
#include <nana/gui/place.hpp>
#include <libpq-fe.h>
#include <iostream>
#include <string>
#include "menu/menu.hpp"


class Login {
public:
    Login()
        : janela_(), titulo_(janela_), inputNome_(inputs_panel_), inputPassword_(inputs_panel_),
            botaoEntrar_(janela_), layout_(janela_), inputs_panel_(janela_)
        {
        setup_window();
        setup_widgets();
        setup_layout();
        setup_events();
    }

    void show() {
        janela_.show();
    }

private:
    nana::form janela_;
    nana::label titulo_;
    nana::panel<true> inputs_panel_;
    nana::textbox inputNome_;
    nana::textbox inputPassword_;
    nana::button botaoEntrar_;
    nana::place layout_;
    nana::place inputs_layout_;
    std::string conninfo_ = "dbname=sistema user=postgres password=5115 host=localhost port=5432";

    void setup_window() {
        janela_.caption("Login");
        janela_.size({400, 250});
    }

    void setup_widgets() {
        titulo_.caption("Bem-vindo!");
        titulo_.text_align(nana::align::center, nana::align_v::center);
        inputNome_.tip_string("Nome");
        inputPassword_.tip_string("Senha");
        inputPassword_.mask('*');
        botaoEntrar_.caption("Entrar");
    }

    void setup_layout() {
        layout_.div(R"(
            <vert margin=10 gap=10
                <titulo weight=30>
                <inputs weight=60>
                <botao weight=40>
            >
        )");

        inputs_layout_.bind(inputs_panel_);
        inputs_layout_.div(R"(
            <vert gap=10
                <inputNome>
                <inputSenha>
            >
        )");
        inputs_layout_["inputNome"] << inputNome_;
        inputs_layout_["inputSenha"] << inputPassword_;
        inputs_layout_.collocate();

        layout_["titulo"] << titulo_;
        layout_["inputs"] << inputs_panel_;  
        layout_["botao"] << botaoEntrar_;
        layout_.collocate();
    }

    bool autenticar_usuario(const std::string& nome, const std::string& senha) {
        PGconn* conn = PQconnectdb(conninfo_.c_str());

        if (PQstatus(conn) != CONNECTION_OK) {
            nana::msgbox m(janela_, "Erro no Banco de Dados");
            m.icon(m.icon_error);
            m << "Falha ao conectar ao banco:\n" << PQerrorMessage(conn);
            m.show();
            PQfinish(conn);
            return false;
        }

        const char* paramValues[2] = { nome.c_str(), senha.c_str() };
        PGresult* res = PQexecParams(
            conn,
            "SELECT COUNT(*) FROM usuarios WHERE nome = $1 AND senha = $2",
            2,
            nullptr,
            paramValues,
            nullptr,
            nullptr,
            0
        );

        bool autenticado = false;
        if (PQresultStatus(res) == PGRES_TUPLES_OK) {
            int count = std::stoi(PQgetvalue(res, 0, 0));
            autenticado = (count > 0);
        } else {
            std::cerr << "Erro na query: " << PQerrorMessage(conn) << std::endl;
        }

        PQclear(res);
        PQfinish(conn);
        return autenticado;
    }

    void setup_events(){
        botaoEntrar_.events().click([this] {
        std::string nome = inputNome_.caption();
        std::string senha = inputPassword_.caption();

        if (nome.empty() || senha.empty()) {
            nana::msgbox m(janela_, "Erro");
            m.icon(m.icon_error);
            m << "Por favor, preencha todos os campos.";
            m.show();
            return;
        }

        if (autenticar_usuario(nome,senha))
        {
            nana::msgbox m(janela_, "Sucesso");
            m.icon(m.icon_information);
            m << "Login realizado com sucesso!";
            m.show();
            janela_.close();
            chamandoMenu();
        } else {
            nana::msgbox m(janela_, "Falha no login");
            m.icon(m.icon_warning);
            m << "Nome de usuário ou senha incorretos.";
            m.show();
        }
        });
        //if(nome == "admin" && senha == "1234")
    }
};

int main() {
    Login login;
    login.show();
    nana::exec();
}


// g++ main.cpp -o main.exe -lnana -lgdi32 -lcomdlg32 -lpng -ljpeg

// g++ -Wall -Wextra main.cpp menu/menu.cpp -o main.exe -lnana -lgdi32 -lcomdlg32 -lpng -ljpeg -lpq

// g++ -Wall -Wextra main.cpp -o main.exe menu/menu.cpp -lnana -lgdi32 -lcomdlg32 -lpng -ljpeg
