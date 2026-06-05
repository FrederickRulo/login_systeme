#pragma once
#include <QMainWindow>
#include <QTimer>
#include <QDateTime>
#include <QLocale>
#include <QKeyEvent>
#include <QCloseEvent>
#include <QLightDM/Greeter>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onLoginClicked();
    void onAuthenticationComplete();
    void onShowPrompt(QString prompt, QLightDM::Greeter::PromptType type);
    void updateClock();
    void onPasswordChanged();

private:
    Ui::MainWindow *ui;
    QTimer            *m_clockTimer;
    QLightDM::Greeter *m_greeter;     // ← LightDM ajouté

    void showError(const QString &msg);
    void showInfo(const QString &msg);
    void clearMessage();
};
