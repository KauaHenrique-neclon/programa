#ifndef MENU_FORM_HPP
#define MENU_FORM_HPP

#include <nana/gui.hpp>
#include <nana/gui/widgets/button.hpp>
#include <nana/gui/widgets/label.hpp>

class MenuForm
{
public:
    MenuForm();

    void show();

private:
    nana::form janela_;
    nana::label titulo_;
    nana::button irTabelas_;
    nana::button irInserir_;
    nana::place layout_;

    void setup_window();
    void setup_widgets();
    void setup_layout();
    void setup_events();
};

// Função para chamar o menu
int chamandoMenu();

#endif // MENU_FORM_HPP
