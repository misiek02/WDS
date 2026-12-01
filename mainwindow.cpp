#include "mainwindow.hh"
#include "ui_mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "canvas.hh"

#include <QToolButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(tr("KOTY — robot ground station"));
    setMinimumSize(1100, 720);
    resize(1440, 900);

    Canvas *canvas = new Canvas(this);
    m_canvas = canvas;
    canvas->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setCentralWidget(canvas);

    // The language menu lives in the top bar instead of a separate menu bar strip.
    menuBar()->hide();
    auto *language = new QToolButton(canvas);
    language->setObjectName("TopBarMenu");
    language->setText(ui->menuLanguage->title());
    language->setMenu(ui->menuLanguage);
    language->setPopupMode(QToolButton::InstantPopup);
    language->setCursor(Qt::PointingHandCursor);
    canvas->addTopBarWidget(language);
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::retranslateUi(){
    ui->retranslateUi(this);
}


void MainWindow::on_actionEnglish_triggered()
{
    qApp->removeTranslator(&translator);
    retranslateUi();
}


void MainWindow::on_actionPolski_triggered()
{
    if (translator.load(":/i18n/translation_pl")) {
        qApp->installTranslator(&translator);
        retranslateUi();
    } else {
        m_canvas->showNotice(tr("Couldn't load the Polish translation"));
    }
}


void MainWindow::on_action_triggered()
{
    if (translator.load(":/i18n/translation_jp")) {
        qApp->installTranslator(&translator);
        retranslateUi();
    } else {
        m_canvas->showNotice(tr("Couldn't load the Japanese translation"));
    }
}
