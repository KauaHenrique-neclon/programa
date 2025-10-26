#include "menu.hpp"

MenuForm::MenuForm()
    : janela_(), titulo_{janela_}, irTabelas_{janela_}, irInserir_{janela_}, layout_{janela_}{
    setup_window();
    setup_widgets();
    setup_layout();
    setup_events();
}

void MenuForm::show(){
    janela_.show();
}

void MenuForm::setup_window(){
    janela_.caption("Menu");
}

void MenuForm::setup_widgets(){
    titulo_.caption("Menu");
    titulo_.text_align(nana::align::center, nana::align_v::center);

    irTabelas_.caption("Tabelas");
    irInserir_.caption("Inserir");
}

void MenuForm::setup_layout(){
    layout_.div(R"(
        <vert margin=10 gap=10
            <titulo weight=10%>
            <horiz weight=50 gap=20 <botoes> >
        >
    )");

    layout_["titulo"] << titulo_;
    layout_.field("botoes") << irTabelas_ << irInserir_;

    layout_.collocate();
}

void MenuForm::setup_events(){
    irInserir_.events().click([this] {
        janela_.close();
        
    });
};


int chamandoMenu()
{
    MenuForm menu;
    menu.show();
    nana::exec();
}