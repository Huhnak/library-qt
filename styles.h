#ifndef STYLES_H
#define STYLES_H

#include <QString>

namespace Theme {

// --- ЦВЕТА ---
// Темная тема
const QString DARK_BACKGROUND = "#2e2e2e";
const QString DARK_FOREGROUND = "#cccccc";
const QString DARK_SELECTION = "#5fa2dd";
const QString DARK_BASE = "#3c3c3c";
const QString DARK_ALTERNATE_BASE = "#353535";
const QString DARK_HIGHLIGHT = "#4d4d4d";

// Светлая тема
const QString LIGHT_BACKGROUND = "#f0f0f0";
const QString LIGHT_FOREGROUND = "#2e2e2e";
const QString LIGHT_SELECTION = "#4a87d3";
const QString LIGHT_BASE = "#ffffff";
const QString LIGHT_ALTERNATE_BASE = "#f4f4f4";
const QString LIGHT_HIGHLIGHT = "#e0e0e0";

// --- QSS ТЕМЫ ---

const QString LIGHT_QSS = QString(R"QSS(
    QMainWindow, QWidget, QDialog {
        background-color: %1;
        color: %2;
    }

    QTreeView, QLineEdit, QSpinBox, QComboBox {
        background-color: %3;
        color: %2;
        border: 1px solid %4;
        selection-background-color: %5;
    }

    QHeaderView::section {
        background-color: %6;
        padding: 4px;
        border: 1px solid %4;
    }

    QPushButton {
        background-color: %5;
        color: white;
        border: none;
        padding: 5px 10px;
        border-radius: 3px;
    }
    QPushButton:hover {
        background-color: #66b5ff;
    }

    QGroupBox {
        border: 1px solid %4;
        margin-top: 10px;
        padding-top: 10px;
    }
    QGroupBox::title {
        subcontrol-origin: margin;
        subcontrol-position: top left;
        padding: 0 5px;
        color: %2;
    }

    /* Стиль для делегата (для BookDelegate) */
    QTreeView::item:selected {
        background-color: %5;
    }
)QSS")
                              .arg(LIGHT_BACKGROUND)
                              .arg(LIGHT_FOREGROUND)
                              .arg(LIGHT_BASE)
                              .arg(LIGHT_HIGHLIGHT)
                              .arg(LIGHT_SELECTION)
                              .arg(LIGHT_ALTERNATE_BASE);

const QString DARK_QSS = QString(R"QSS(
    QMainWindow, QWidget, QDialog {
        background-color: %1;
        color: %2;
    }

    QTreeView, QLineEdit, QSpinBox, QComboBox {
        background-color: %3;
        color: %2;
        border: 1px solid %4;
        selection-background-color: %5;
    }

    QHeaderView::section {
        background-color: %6;
        color: %2;
        padding: 4px;
        border: 1px solid %4;
    }

    QPushButton {
        background-color: %5;
        color: white;
        border: none;
        padding: 5px 10px;
        border-radius: 3px;
    }
    QPushButton:hover {
        background-color: #49729d;
    }

    QGroupBox {
        border: 1px solid %4;
        margin-top: 10px;
        padding-top: 10px;
    }
    QGroupBox::title {
        subcontrol-origin: margin;
        subcontrol-position: top left;
        padding: 0 5px;
        color: %2;
    }

    /* Стиль для делегата (для BookDelegate) */
    QTreeView::item:selected {
        background-color: %5;
    }
)QSS")
                             .arg(DARK_BACKGROUND)
                             .arg(DARK_FOREGROUND)
                             .arg(DARK_BASE)
                             .arg(DARK_HIGHLIGHT)
                             .arg(DARK_SELECTION)
                             .arg(DARK_ALTERNATE_BASE);
}

#endif // STYLES_H
