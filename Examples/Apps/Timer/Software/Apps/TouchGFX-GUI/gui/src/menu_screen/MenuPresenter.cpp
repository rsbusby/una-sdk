#include <gui/menu_screen/MenuView.hpp>
#include <gui/menu_screen/MenuPresenter.hpp>

MenuPresenter::MenuPresenter(MenuView& v)
    : view(v)
{
}

void MenuPresenter::activate()
{
    model->resetIdleTimer();
    // The value label is owned by MenuView::syncRunning (set duration, or the
    // remaining time of an active countdown).
}

void MenuPresenter::deactivate()
{
}

void MenuPresenter::startTimer()
{
    model->startTimer(model->getEditTimer());
}
