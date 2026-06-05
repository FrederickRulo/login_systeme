#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTimer>
#include <QDateTime>
#include <QLocale>
#include <QKeyEvent>
#include <QCloseEvent>
#include <QLightDM/Greeter>
#include <QLightDM/SessionsModel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_clockTimer(new QTimer(this))
    , m_greeter(new QLightDM::Greeter(this))  // ← LightDM
{
    ui->setupUi(this);

    // Horloge
    connect(m_clockTimer, &QTimer::timeout,
            this, &MainWindow::updateClock);
    m_clockTimer->start(1000);
    updateClock();

    // LightDM
   m_greeter->connectSync();

    connect(m_greeter, &QLightDM::Greeter::authenticationComplete,
            this, &MainWindow::onAuthenticationComplete);

    connect(m_greeter, &QLightDM::Greeter::showPrompt,
            this, &MainWindow::onShowPrompt);

    // Sessions disponibles
    QLightDM::SessionsModel *sessions = new QLightDM::SessionsModel(
        QLightDM::SessionsModel::LocalSessions, this);
    for (int i = 0; i < sessions->rowCount(QModelIndex()); ++i) {
        QString key   = sessions->data(sessions->index(i, 0),
                                     QLightDM::SessionsModel::KeyRole).toString();
        QString label = sessions->data(sessions->index(i, 0),
                                       Qt::DisplayRole).toString();
        ui->sessionCombo->addItem(label, key);
    }

    // Interface
    connect(ui->loginButton, &QPushButton::clicked,
            this, &MainWindow::onLoginClicked);

    connect(ui->passwordEdit, &QLineEdit::returnPressed,
            this, &MainWindow::onLoginClicked);

    connect(ui->usernameEdit, &QLineEdit::returnPressed,
            ui->passwordEdit, QOverload<>::of(&QLineEdit::setFocus));

    connect(ui->passwordEdit, &QLineEdit::textChanged,
            this, &MainWindow::onPasswordChanged);

    ui->usernameEdit->setFocus();
    clearMessage();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Horloge
void MainWindow::updateClock()
{
    QDateTime now = QDateTime::currentDateTime();
    ui->label->setText(now.toString("HH:mm"));
    QLocale fr(QLocale::French);
    ui->label_2->setText(
        fr.toString(now.date(), "dddd dd MMMM yyyy"));
}

// Bouton Se connecter
void MainWindow::onLoginClicked()
{
    QString username = ui->usernameEdit->text().trimmed();

    if (username.isEmpty()) {
        showError("Veuillez entrer un nom d'utilisateur !");
        ui->usernameEdit->setFocus();
        return;
    }

    if (ui->passwordEdit->text().isEmpty()) {
        showError("Veuillez entrer un mot de passe !");
        ui->passwordEdit->setFocus();
        return;
    }

    clearMessage();
    ui->loginButton->setEnabled(false);
    ui->loginButton->setText("Connexion...");

    // Démarrer l'authentification LightDM
    m_greeter->authenticate(username);
}

// LightDM demande le mot de passe
void MainWindow::onShowPrompt(QString prompt,
                              QLightDM::Greeter::PromptType type)
{
    Q_UNUSED(prompt)
    if (type == QLightDM::Greeter::PromptTypeSecret)
        m_greeter->respond(ui->passwordEdit->text());
    else
        m_greeter->respond(ui->usernameEdit->text().trimmed());
}

// LightDM : auth terminée
void MainWindow::onAuthenticationComplete()
{
    ui->loginButton->setEnabled(true);
    ui->loginButton->setText("Se connecter");

    if (m_greeter->isAuthenticated()) {
        showInfo("Connexion réussie ! Chargement...");
        QString sessionKey = ui->sessionCombo->currentData().toString();
        if (sessionKey.isEmpty())
            m_greeter->startSessionSync();
        else
            m_greeter->startSessionSync(sessionKey);
    } else {
        showError("Nom d'utilisateur ou mot de passe incorrect !");
        ui->passwordEdit->clear();
        ui->passwordEdit->setFocus();
    }
}

// Effacer message
void MainWindow::onPasswordChanged()
{
    clearMessage();
}

// Messages
void MainWindow::showError(const QString &msg)
{
    ui->messageLabel->setText(msg);
    ui->messageLabel->setStyleSheet(
        "color: #e74c3c; font-size: 13px;"
        "padding: 4px 8px;"
        "background: rgba(231,76,60,0.1);"
        "border-radius: 6px;");
    ui->messageLabel->show();
}

void MainWindow::showInfo(const QString &msg)
{
    ui->messageLabel->setText(msg);
    ui->messageLabel->setStyleSheet(
        "color: #2ecc71; font-size: 13px;"
        "padding: 4px 8px;"
        "background: rgba(46,204,113,0.1);"
        "border-radius: 6px;");
    ui->messageLabel->show();
}

void MainWindow::clearMessage()
{
    ui->messageLabel->clear();
    ui->messageLabel->hide();
}

// Bloquer fermeture
void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        event->ignore();
        return;
    }
    QMainWindow::keyPressEvent(event);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    event->ignore();
}
