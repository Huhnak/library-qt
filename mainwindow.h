#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QUndoStack>
#include <QSortFilterProxyModel>
#include "librarymodel.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_toolButton_clicked();

    void on_toolButton_2_clicked();

    void on_toolButton_3_clicked();

    void on_treeView_customContextMenuRequested(const QPoint &pos);
    void on_actionSaveJson_triggered();
    void on_actionOpenJson_triggered();
    void on_actionSaveXml_triggered();
    void on_actionOpenXml_triggered();

    void on_toggleTheme_clicked();
    void on_lineEdit_textEdited(const QString &arg1);

private:
    QSortFilterProxyModel *proxyModel;
    void setupUIComponents();
    Ui::MainWindow *ui;
    QUndoStack *m_undoStack;
    void applyTheme(const QString& qss);
    bool isDarkTheme = false;
    LibraryModel* model;
    void setupModels();
};
#endif // MAINWINDOW_H
