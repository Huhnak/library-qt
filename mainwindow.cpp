#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "librarymodel.h"
#include "./additemdialogue.h"
#include "edititemdialog.h"
#include <QInputDialog>
#include "librarycommands.h"
#include <QFileDialog>
#include <QMessageBox>
#include "bookdelegate.h"
#include "styles.h"


const int FILTER_COLUMN_ALL = -1;
const int BOOK_COLUMNS = 5;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    model = new LibraryModel();
    ui->treeView->setModel(model);
    ui->treeView->setDragDropMode(QAbstractItemView::InternalMove);
    ui->treeView->setDragEnabled(true);
    ui->treeView->setAcceptDrops(true);
    ui->treeView->setDropIndicatorShown(true);
    ui->treeView->setContextMenuPolicy(Qt::CustomContextMenu);
    m_undoStack = new QUndoStack(this);
    QAction *undoAction = m_undoStack->createUndoAction(this, tr("&Отменить"));
    QAction *redoAction = m_undoStack->createRedoAction(this, tr("&Повторить"));
    this->addAction(undoAction);
    this->addAction(redoAction);

    if (ui->action_4) {
        // 1. Подключение вызова функции: Action -> Stack::undo()
        connect(ui->action_4, &QAction::triggered, m_undoStack, &QUndoStack::undo);

        // 2. Автоматическое включение/выключение: Stack::canUndoChanged(bool) -> Action::setEnabled(bool)
        connect(m_undoStack, &QUndoStack::canUndoChanged, ui->action_4, &QAction::setEnabled);

        // 3. Автоматическое обновление текста (например, "Отменить Добавить Книгу"):
        // Stack::undoTextChanged(QString) -> Action::setText(QString)
        //connect(m_undoStack, &QUndoStack::undoTextChanged, ui->action_4, &QAction::setText);

        // Начальная настройка:
        ui->action_4->setShortcuts(QKeySequence::Undo);
        ui->action_4->setEnabled(m_undoStack->canUndo()); // Установить начальное состояние (выключено)
    }
    if (ui->action_5) {
        connect(ui->action_5, &QAction::triggered, m_undoStack, &QUndoStack::redo);
        connect(m_undoStack, &QUndoStack::canRedoChanged, ui->action_5, &QAction::setEnabled);
        ui->action_5->setShortcuts(QKeySequence::Redo);
        ui->action_5->setEnabled(m_undoStack->canRedo());
    }

    ui->treeView->setItemDelegate(new BookDelegate(ui->treeView));
    applyTheme(Theme::LIGHT_QSS);


    proxyModel = new QSortFilterProxyModel(this);
    setupModels();
    setupUIComponents();

}
void MainWindow::setupModels()
{
    proxyModel->setSourceModel(model);
    // --- Фильтрация: Case-insensitive ---
    proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    // --- Фильтрация: По всем колонкам (-1) ---
    proxyModel->setFilterKeyColumn(FILTER_COLUMN_ALL);

    // Устанавливаем прокси-модель в treeView
    ui->treeView->setModel(proxyModel);

    ui->treeView->setItemDelegate(new BookDelegate(ui->treeView));

    // Настройка ширины колонок
    ui->treeView->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->treeView->resizeColumnToContents(1);
    ui->treeView->resizeColumnToContents(2);
    ui->treeView->resizeColumnToContents(3);
    ui->treeView->resizeColumnToContents(4);
}
void MainWindow::setupUIComponents()
{
    // --- 1. Поиск (QSortFilterProxyModel): Подключаем ui->lineEdit ---
    // ui->lineEdit - это QLineEdit с placeholderText "Поиск..."
    // connect(ui->lineEdit, &QLineEdit::textChanged, this, &MainWindow::on_lineEdit_textChanged);

    // --- 2. Тема (Действие) ---
    QAction *toggleThemeAction = new QAction(tr("Переключить тему (Ctrl+T)"), this);
    toggleThemeAction->setShortcut(QKeySequence("Ctrl+T"));

    QMenu *editMenu = nullptr;
    // Ищем меню "Правка" [cite: 9]
    QList<QMenu *> menus = ui->menubar->findChildren<QMenu *>();
    for (QMenu *menu : menus) {
        if (menu->objectName() == "menu_2") { // menu_2 - это "Правка"
            editMenu = menu;
            break;
        }
    }

    if (editMenu) {
        editMenu->addAction(toggleThemeAction);
    } else {
        // Fallback: добавляем на тулбар
        // ui->toolBar->addAction(toggleThemeAction);
        // В данном UI нет тулбара, оставляем только в меню
    }

    }
void MainWindow::on_lineEdit_textEdited(const QString &searchText)
{
    // Фильтруем прокси-модель по новому тексту (Case-insensitive)
    QRegularExpression regExp(searchText, QRegularExpression::CaseInsensitiveOption);
    proxyModel->setFilterRegularExpression(regExp);
}
MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::applyTheme(const QString& qss)
{
    qApp->setStyleSheet(qss);
}
void MainWindow::on_toggleTheme_clicked()
{
    isDarkTheme = !isDarkTheme;
    if (isDarkTheme) {
        applyTheme(Theme::DARK_QSS);
    } else {
        applyTheme(Theme::LIGHT_QSS);
    }
}
void MainWindow::on_toolButton_clicked()
{
    AddItemDialog dialog(this);
    QModelIndex parentIndex = ui->treeView->currentIndex();
    QStringList availableTypes;
    if(model->getType(parentIndex) == Library){
        availableTypes.append("Жанр");}
    else if(model->getType(parentIndex) == Genre){
        availableTypes.append("Книга");
    }
    availableTypes.append("Библиотека");
    dialog.setAvailableTypes(availableTypes);
    QStringList availableGenres = model->getAllGenreNames();
    dialog.setAvailableGenres(availableGenres);
    if (dialog.exec() == QDialog::Accepted) {
        QString typeName = dialog.getType();
        QVariantList data;
        ItemType itemType = Root;

        if (typeName == "Книга") {
            data = dialog.getBookData();
            itemType = Book;
        } else if (typeName == "Жанр") {
            data << QVariant(dialog.getBookData()[0]);
            itemType = Genre;
        } else if (typeName == "Библиотека") {
            data << QVariant(dialog.getBookData()[0]);
            itemType = Library;
            parentIndex = QModelIndex(); // Убедимся, что добавляем на корневом уровне
        } else {
            return;
        }

        // --- ЗАМЕНА ПРЯМОГО ВЫЗОВА НА КОМАНДУ ---
        QUndoCommand *addCommand = new AddItemCommand(
            model,
            parentIndex,
            data,
            itemType
            );
        m_undoStack->push(addCommand);

    }
    // QModelIndex parentIndex = ui->treeView->currentIndex();
    // model->insertLibrary(parentIndex.row(),{QVariant("Библиотека")},parentIndex);
}


void MainWindow::on_toolButton_2_clicked()
{
    QModelIndex currentIndex = ui->treeView->currentIndex();
    QModelIndex parentIndex = currentIndex.parent();
    model->removeRows(currentIndex.row(),1,parentIndex);
}


void MainWindow::on_toolButton_3_clicked()
{
}


void MainWindow::on_treeView_customContextMenuRequested(const QPoint &pos)
{
    // QModelIndex index = ui->treeView->selectionModel()->currentIndex();
    QModelIndex index = ui->treeView->indexAt(pos);
    if (!index.isValid()) {
        return;
    }
    TreeItem *item = model->getItem(index);
    // Получаем тип элемента. Используем data(Qt::UserRole) для надежного определения типа.
    // NOTE: index.sibling(index.row(), 0) гарантирует, что мы смотрим на первую колонку.
    ItemType itemType = model->getType(index);

    // 2. Создание меню и действий
    QMenu menu(this);
    QAction *editAction = menu.addAction(tr("Редактировать"));
    QAction *deleteAction = menu.addAction(tr("Удалить"));
    QAction *copyDataAction = menu.addAction(tr("Копировать данные"));

    // 3. Показ меню в глобальных координатах
    QAction *selectedAction = menu.exec(ui->treeView->viewport()->mapToGlobal(pos));

    // 4. Обработка выбора пользователя
    if (selectedAction == editAction) {
        if (itemType == Book) {
            // Редактирование КНИГИ (требуется EditItemDialog и 5 колонок)

            // --- Шаг 1: Корректно получаем данные для всех 5 колонок Книги ---
            const int columnCount = 5;
            QVariantList initialData;

            for (int col = 0; col < columnCount; ++col) {
                QModelIndex column_index = index.sibling(index.row(), col);
                // Запрашиваем данные по роли Qt::EditRole, так как они могут отличаться от Qt::DisplayRole
                //  << model->data(column_index, Qt::EditRole);
                initialData << model->data(index.sibling(index.row(), col), Qt::EditRole);
            }

            // NOTE: Предполагаем, что конструктор EditItemDialog принимает (QVariantList data, QWidget* parent)
            // Мы убрали 'model->getType(index)' из конструктора, так как он не должен принимать тип.
            EditItemDialog dialog(initialData,model->getType(index), ui->treeView);

            if (dialog.exec() == QDialog::Accepted) {
                QVariantList newBookData = dialog.getBookData();

                // // --- Шаг 2: ИСПРАВЛЕНО: Обновляем каждую колонку отдельно через setData() ---
                // for (int col = 0; col < newBookData.size(); ++col) {
                //     QModelIndex column_index = index.sibling(index.row(), col);

                //     // Используем setData() для обновления значения.
                //     model->setData(column_index, newBookData.at(col), Qt::EditRole);
                // }
                QUndoCommand *editCommand = new EditItemCommand(
                    model,
                    index,
                    newBookData
                    );
                m_undoStack->push(editCommand);
            }
        } else if (itemType == Genre || itemType == Library) {
            // Редактирование ГРУППЫ (только название в колонке 0)

            QString initialName = model->data(index.sibling(index.row(), 0), Qt::EditRole).toString();
            bool ok;

            QString newName = QInputDialog::getText(this, tr("Редактировать название"),
                                                    tr("Новое название:"), QLineEdit::Normal,
                                                    initialName, &ok);

            if (ok && !newName.isEmpty()) {
                // Обновляем только первую колонку
                // model->setData(index.sibling(index.row(), 0), newName, Qt::EditRole);
                QVariantList newData = QVariantList({newName});

                // --- ЗАМЕНА ПРЯМОГО ВЫЗОВА НА КОМАНДУ (РЕДАКТИРОВАНИЕ) ---
                QUndoCommand *editCommand = new EditItemCommand(
                    model,
                    index,
                    newData
                    );
                m_undoStack->push(editCommand);
            }
        }
    } else if (selectedAction == deleteAction) {
        QUndoCommand *removeCommand = new RemoveItemCommand(
            model,
            index
            );
        m_undoStack->push(removeCommand);
    }
    else if(selectedAction == copyDataAction){
        // Ваш код для копирования данных
    }
}

void MainWindow::on_actionSaveJson_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    tr("Сохранить библиотеку (JSON)"),
                                                    "",
                                                    tr("Файлы библиотеки (*.json);;Все файлы (*.*)"));

    if (fileName.isEmpty()) return;

    if (model->saveToFile(fileName, false)) { // false = JSON
        QMessageBox::information(this, tr("Сохранение"), tr("Данные успешно сохранены в JSON."));
        m_undoStack->setClean();
    } else {
        QMessageBox::critical(this, tr("Ошибка"), tr("Не удалось сохранить данные в файл JSON."));
    }
}

void MainWindow::on_actionOpenJson_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Открыть библиотеку (JSON)"),
                                                    "",
                                                    tr("Файлы библиотеки (*.json);;Все файлы (*.*)"));

    if (fileName.isEmpty()) return;

    if (model->loadFromFile(fileName, false)) { // false = JSON
        m_undoStack->clear();
        m_undoStack->setClean();
        QMessageBox::information(this, tr("Загрузка"), tr("Данные успешно загружены из JSON."));
    } else {
        QMessageBox::critical(this, tr("Ошибка"), tr("Не удалось загрузить данные из файла JSON."));
    }
}
void MainWindow::on_actionSaveXml_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    tr("Сохранить библиотеку (XML)"),
                                                    "",
                                                    tr("Файлы библиотеки (*.xml);;Все файлы (*.*)"));

    if (fileName.isEmpty()) return;

    if (model->saveToFile(fileName, true)) { // true = XML
        QMessageBox::information(this, tr("Сохранение"), tr("Данные успешно сохранены в XML."));
        m_undoStack->setClean();
    } else {
        QMessageBox::critical(this, tr("Ошибка"), tr("Не удалось сохранить данные в файл XML."));
    }
}

void MainWindow::on_actionOpenXml_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Открыть библиотеку (XML)"),
                                                    "",
                                                    tr("Файлы библиотеки (*.xml);;Все файлы (*.*)"));

    if (fileName.isEmpty()) return;

    if (model->loadFromFile(fileName, true)) { // true = XML
        m_undoStack->clear();
        m_undoStack->setClean();
        QMessageBox::information(this, tr("Загрузка"), tr("Данные успешно загружены из XML."));
    } else {
        QMessageBox::critical(this, tr("Ошибка"), tr("Не удалось загрузить данные из файла XML."));
    }
}

