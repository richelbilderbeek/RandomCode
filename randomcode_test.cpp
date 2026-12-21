// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include <QApplication>
#include <QKeyEvent>
#include <QPushButton>
#include <QTextEdit>
#include <QTimer>

#include "qtrandomcodemaindialog.h"
#include "qtrandomcodemenudialog.h"
#include "randomcodemenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

void test_menu_dialog()
{
  ribi::RandomCodeMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"RandomCode", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"RandomCode"} ) == 0, "Create random code");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(100);
}

void press_key(QWidget& w, const Qt::Key key)
{
  QKeyEvent e(QEvent::KeyPress, key, Qt::NoModifier);
  QApplication::sendEvent(&w, &e);
}

void test_qt_main_dialog()
{
  ribi::QtRandomCodeMainDialog d;
  d.show();
  QTextEdit * const text = d.findChild<QTextEdit*>();
  check(!text->toPlainText().isEmpty(), "Random code is shown at the start");
  text->clear();
  d.findChild<QPushButton*>("button_generate")->click();
  check(!text->toPlainText().isEmpty(), "Generate random code");
  press_key(d, Qt::Key_A);
  check(d.isVisible(), "Another key does not close the dialog");
  press_key(d, Qt::Key_Escape);
  check(!d.isVisible(), "Escape closes the dialog");
}

void test_qt_menu_dialog()
{
  ribi::QtRandomCodeMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  press_key(d, Qt::Key_A);
  check(d.isVisible(), "Another key does not close the menu");
  press_key(d, Qt::Key_Escape);
  check(!d.isVisible(), "Escape closes the menu");
  d.show();
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
