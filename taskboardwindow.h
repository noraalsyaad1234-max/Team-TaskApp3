#ifndef TASKBOARDWINDOW_H
#define TASKBOARDWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>

class TaskBoardWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit TaskBoardWindow(const QString &username, QWidget *parent = nullptr);

private slots:
    void onAddTaskClicked();

private:
    void loadTasks();

    QString currentUsername;
    QWidget *centralWidget;

    QWidget *topBar;
    QHBoxLayout *topLayout;
    QLineEdit *txtTaskInput;
    QPushButton *btnAddTask;

    QWidget *columnsContainer;
    QHBoxLayout *columnsLayout;

    QVBoxLayout *colTodoLayout;
    QVBoxLayout *colDoingLayout;
    QVBoxLayout *colDoneLayout;

    QListWidget *listTodo;
    QListWidget *listDoing;
    QListWidget *listDone;

    QLabel *lblTodo;
    QLabel *lblDoing;
    QLabel *lblDone;
};

#endif // TASKBOARDWINDOW_H