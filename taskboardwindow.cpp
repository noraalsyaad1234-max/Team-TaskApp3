#include "taskboardwindow.h"
#include "databasemanager.h"
#include <QDateTime>
#include <QMessageBox>

TaskBoardWindow::TaskBoardWindow(const QString &username, QWidget *parent)
    : QMainWindow(parent), currentUsername(username) {

    this->resize(1000, 650);
    this->setWindowTitle("TeamTask Workspace - User: " + username);
    this->setStyleSheet("QMainWindow { background-color: #F7FAFC; }");

    centralWidget = new QWidget(this);
    this->setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // الجزء العلوي: إدخال البيانات
    topBar = new QWidget(this);
    topLayout = new QHBoxLayout(topBar);
    topLayout->setContentsMargins(0, 0, 0, 0);

    txtTaskInput = new QLineEdit(this);
    txtTaskInput->setPlaceholderText("Create a new task...");
    txtTaskInput->setStyleSheet(
        "QLineEdit { border: 1.5px solid #CBD5E0; border-radius: 8px; padding: 10px; "
        "background-color: #FFFFFF; font-size: 14px; color: #2D3748; }"
        "QLineEdit:focus { border: 1.5px solid #007BFF; }"
        );

    btnAddTask = new QPushButton("Add Task +", this);
    btnAddTask->setFixedSize(140, 42);
    btnAddTask->setCursor(Qt::PointingHandCursor);
    btnAddTask->setStyleSheet(
        "QPushButton { background-color: #007BFF; color: white; border-radius: 8px; "
        "font-size: 14px; font-weight: bold; border: none; }"
        "QPushButton:hover { background-color: #0056b3; }"
        );

    topLayout->addWidget(txtTaskInput);
    topLayout->addWidget(btnAddTask);
    mainLayout->addWidget(topBar);

    // الجزء السفلي: الأعمدة الثلاثة
    columnsContainer = new QWidget(this);
    columnsLayout = new QHBoxLayout(columnsContainer);
    columnsLayout->setSpacing(20);
    columnsLayout->setContentsMargins(0, 0, 0, 0);

    QString listStyle = "QListWidget { background-color: #FFFFFF; border: 1.5px solid #E2E8F0; "
                        "border-radius: 12px; padding: 10px; font-size: 14px; color: #2D3748; }"
                        "QListWidget::item { border-bottom: 1px solid #EDF2F7; padding: 8px; margin-bottom: 4px; }";

    // --- عمود To Do ---
    QWidget *colTodo = new QWidget(this);
    colTodoLayout = new QVBoxLayout(colTodo);
    lblTodo = new QLabel("To Do", this);
    lblTodo->setStyleSheet("font-size: 18px; font-weight: bold; color: #E53E3E;"); // أحمر
    listTodo = new QListWidget(this);
    listTodo->setStyleSheet(listStyle);
    colTodoLayout->addWidget(lblTodo);
    colTodoLayout->addWidget(listTodo);

    // --- عمود In Progress ---
    QWidget *colDoing = new QWidget(this);
    colDoingLayout = new QVBoxLayout(colDoing);
    lblDoing = new QLabel("In Progress", this);
    lblDoing->setStyleSheet("font-size: 18px; font-weight: bold; color: #D69E2E;"); // أصفر/برتقالي
    listDoing = new QListWidget(this);
    listDoing->setStyleSheet(listStyle);
    colDoingLayout->addWidget(lblDoing);
    colDoingLayout->addWidget(listDoing);

    // --- عمود Completed ---
    QWidget *colDone = new QWidget(this);
    colDoneLayout = new QVBoxLayout(colDone);
    lblDone = new QLabel("Completed", this);
    lblDone->setStyleSheet("font-size: 18px; font-weight: bold; color: #38A169;"); // أخضر
    listDone = new QListWidget(this);
    listDone->setStyleSheet(listStyle);
    colDoneLayout->addWidget(lblDone);
    colDoneLayout->addWidget(listDone);

    // تفعيل السحب والإفلات برمجياً بين القوائم
    QList<QListWidget*> lists = {listTodo, listDoing, listDone};
    for (QListWidget* list : lists) {
        list->setDragEnabled(true);
        list->setAcceptDrops(true);
        list->setDropIndicatorShown(true);
        list->setDefaultDropAction(Qt::MoveAction);
    }

    columnsLayout->addWidget(colTodo);
    columnsLayout->addWidget(colDoing);
    columnsLayout->addWidget(colDone);
    mainLayout->addWidget(columnsContainer);

    connect(btnAddTask, &QPushButton::clicked, this, &TaskBoardWindow::onAddTaskClicked);

    loadTasks();
}

void TaskBoardWindow::onAddTaskClicked() {
    QString title = txtTaskInput->text().trimmed();
    if (title.isEmpty()) return;

    QDateTime current = QDateTime::currentDateTime();

    if (DatabaseManager::getInstance().addTask(title, "Todo", current, currentUsername)) {
        QString itemText = title + "\n(" + current.toString("yyyy-MM-dd hh:mm AP") + ")";
        listTodo->addItem(itemText);
        txtTaskInput->clear();
    }
}

void TaskBoardWindow::loadTasks() {
    listTodo->clear();
    listDoing->clear();
    listDone->clear();

    QSqlQuery query = DatabaseManager::getInstance().getTasks(currentUsername);
    while (query.next()) {
        QString title = query.value("title").toString();
        QString status = query.value("status").toString();
        QString dt = query.value("datetime").toString();
        QString itemText = title + "\n(" + dt + ")";

        if (status == "Todo") listTodo->addItem(itemText);
        else if (status == "Doing") listDoing->addItem(itemText);
        else if (status == "Done") listDone->addItem(itemText);
    }
}