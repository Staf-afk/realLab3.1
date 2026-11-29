#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QComboBox>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QMessageBox>
#include <QFormLayout>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QRandomGenerator>
#include <QPen>
#include <QBrush>

#include "../include/BinaryTree.hpp"
#include "../include/Exceptions.hpp"
#include "../include/Traversal.hpp"
#include "../src/BinaryTree.tpp"

#include <sstream>
#include <iostream>

class TreeNodeItem : public QGraphicsEllipseItem {
public:
    TreeNodeItem(const QString& text, qreal x, qreal y) {
        const qreal d = 44.0;
        const qreal r = d / 2.0;

        setRect(0, 0, d, d);
        setPos(x - r, y - r);
        setBrush(Qt::white);
        setPen(QPen(Qt::black, 2));

        auto* textItem = new QGraphicsTextItem(text, this);
        QFont font = textItem->font();
        font.setBold(true);
        font.setPointSize(10);
        textItem->setFont(font);
        textItem->setDefaultTextColor(Qt::black);

        QRectF bounds = textItem->boundingRect();
        textItem->setPos(r - bounds.width() / 2.0, r - bounds.height() / 2.0);
    }
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow() {
        setWindowTitle("ЛР-1: Бинарное дерево (Вариант 1)");
        resize(1100, 750);

        auto* centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);

        auto* mainLayout = new QHBoxLayout(centralWidget);

        auto* controlLayout = new QVBoxLayout();
        auto* formLayout = new QFormLayout();

        inputValue = new QLineEdit();
        inputValue->setPlaceholderText("Например: 5");
        btnInsert = new QPushButton("Вставить значение");
        btnGenerate = new QPushButton("Сгенерировать случайное дерево (20)");
        btnClear = new QPushButton("Очистить дерево");

        formLayout->addRow(new QLabel("<b>Элемент (вставка):</b>"), inputValue);
        formLayout->addRow(btnInsert);
        formLayout->addRow(btnGenerate);
        formLayout->addRow(btnClear);

        formLayout->addRow(new QLabel("<hr><b>Удаление:</b>"));

        inputRemove = new QLineEdit();
        inputRemove->setPlaceholderText("Значение для удаления");
        btnRemove = new QPushButton("Удалить значение");

        formLayout->addRow(inputRemove);
        formLayout->addRow(btnRemove);

        formLayout->addRow(new QLabel("<hr><b>Обходы:</b>"));

        comboTraversal = new QComboBox();
        comboTraversal->addItems({"KLP", "KPL", "LPK", "LKP", "PLK", "PKL"});
        btnTraverse = new QPushButton("Выполнить обход");
        btnSerialize = new QPushButton("Сериализовать в строку");

        formLayout->addRow(new QLabel("Тип обхода:"), comboTraversal);
        formLayout->addRow(btnTraverse);
        formLayout->addRow(btnSerialize);

        formLayout->addRow(new QLabel("<hr><b>Чтение из строки:</b>"));

        inputDeserialize = new QLineEdit();
        inputDeserialize->setPlaceholderText("Числа через пробел (напр. 10 5 15)");
        btnDeserialize = new QPushButton("Прочитать из строки");

        formLayout->addRow(inputDeserialize);
        formLayout->addRow(btnDeserialize);

        formLayout->addRow(new QLabel("<hr><b>Формат «узел-родитель»:</b>"));

        inputParent = new QLineEdit();
        inputParent->setPlaceholderText("напр. 10:null;5:10;15:10");
        btnSerializeParent = new QPushButton("Сериализовать (узел-родитель)");
        btnDeserializeParent = new QPushButton("Прочитать (узел-родитель)");

        formLayout->addRow(inputParent);
        formLayout->addRow(btnSerializeParent);
        formLayout->addRow(btnDeserializeParent);

        formLayout->addRow(new QLabel("<hr><b>Поиск по пути:</b>"));

        inputPath = new QLineEdit();
        inputPath->setPlaceholderText("Только L и R (напр. LR)");
        btnFindByPath = new QPushButton("Найти по пути");

        formLayout->addRow(inputPath);
        formLayout->addRow(btnFindByPath);

        formLayout->addRow(new QLabel("<hr><b>Извлечение поддерева:</b>"));

        inputExtract = new QLineEdit();
        inputExtract->setPlaceholderText("Значение узла");
        btnExtract = new QPushButton("Извлечь поддерево");

        formLayout->addRow(inputExtract);
        formLayout->addRow(btnExtract);

        formLayout->addRow(new QLabel("<hr><b>Функции:</b>"));

        btnMap = new QPushButton("Map (x * 2)");
        btnWhere = new QPushButton("Where (x > 5)");

        formLayout->addRow(btnMap);
        formLayout->addRow(btnWhere);

        formLayout->addRow(new QLabel("<hr><b>Балансировка:</b>"));
        btnBalance = new QPushButton("Балансировать дерево (O(n))");
        formLayout->addRow(btnBalance);

        controlLayout->addLayout(formLayout);
        controlLayout->addStretch();

        textLog = new QTextEdit();
        textLog->setReadOnly(true);
        textLog->setMinimumHeight(200);
        controlLayout->addWidget(new QLabel("<b>Лог / Результат:</b>"));
        controlLayout->addWidget(textLog);

        scene = new QGraphicsScene(this);
        view = new QGraphicsView(scene);
        view->setRenderHint(QPainter::Antialiasing);
        view->setBackgroundBrush(Qt::lightGray);

        mainLayout->addLayout(controlLayout, 1);
        mainLayout->addWidget(view, 2);

        connect(btnInsert, &QPushButton::clicked, this, &MainWindow::onInsert);
        connect(btnGenerate, &QPushButton::clicked, this, &MainWindow::onGenerate);
        connect(btnClear, &QPushButton::clicked, this, &MainWindow::onClear);
        connect(btnRemove, &QPushButton::clicked, this, &MainWindow::onRemove);
        connect(btnTraverse, &QPushButton::clicked, this, &MainWindow::onTraverse);
        connect(btnSerialize, &QPushButton::clicked, this, &MainWindow::onSerialize);
        connect(btnDeserialize, &QPushButton::clicked, this, &MainWindow::onDeserialize);
        connect(btnSerializeParent, &QPushButton::clicked, this, &MainWindow::onSerializeParent);
        connect(btnDeserializeParent, &QPushButton::clicked, this, &MainWindow::onDeserializeParent);
        connect(btnFindByPath, &QPushButton::clicked, this, &MainWindow::onFindByPath);
        connect(btnExtract, &QPushButton::clicked, this, &MainWindow::onExtractSubtree);
        connect(btnMap, &QPushButton::clicked, this, &MainWindow::onMap);
        connect(btnWhere, &QPushButton::clicked, this, &MainWindow::onWhere);
        connect(btnBalance, &QPushButton::clicked, this, &MainWindow::onBalance);
    }

private slots:
    void onInsert() {
        bool ok;
        int val = inputValue->text().toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "Ошибка", "Введите целое число!");
            return;
        }
        tree.insertNode(val);
        inputValue->clear();
        log(QString("Вставлено: %1").arg(val));
        redrawTree();
    }

    void onGenerate() {
        tree = BinaryTree<int>();
        for (int i = 0; i < 20; ++i) {
            tree.insertNode(QRandomGenerator::global()->bounded(1, 100));
        }
        log("Сгенерировано дерево из 20 элементов.");
        redrawTree();
    }

    void onClear() {
        tree.clear();
        log("Дерево очищено.");
        redrawTree();
    }

    void onRemove() {
        bool ok;
        int val = inputRemove->text().toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "Ошибка", "Введите целое число!");
            return;
        }
        try {
            bool removed = tree.remove(val);
            if (removed) log(QString("Удалено: %1").arg(val));
            else         log(QString("Не найдено для удаления: %1").arg(val));
            inputRemove->clear();
            redrawTree();
        } catch (const std::exception& e) {
            log(QString("Ошибка удаления: %1").arg(e.what()));
        }
    }

    void onTraverse() {
        QString type = comboTraversal->currentText();
        try {
            Traversal t = traversalFromString(type.toStdString());
            auto vec = tree.traverse(t);
            QStringList list;
            for (int v : vec) list << QString::number(v);
            log(QString("Обход %1:\n%2").arg(type, list.join(", ")));
        } catch (const std::exception& e) {
            log(QString("Ошибка обхода: %1").arg(e.what()));
        }
    }

    void onSerialize() {
        try {
            QString type = comboTraversal->currentText();
            std::string s = tree.serialize(type.toStdString());   // строковая перегрузка
            log(QString("Сериализация (%1):\n%2").arg(type, QString::fromStdString(s)));
        } catch (const std::exception& e) {
            log(QString("Ошибка Сериализации: %1").arg(e.what()));
        }
    }

    void onDeserialize() {
        try {
            QString type = comboTraversal->currentText();
            std::string s = inputDeserialize->text().toStdString();
            if (s.empty()) {
                log("Ошибка: строка пуста.");
                return;
            }
            tree = BinaryTree<int>::deserialize(s, type.toStdString());   // строковая перегрузка
            log(QString("Дерево прочитано из строки (обход %1).").arg(type));
            redrawTree();
        } catch (const std::exception& e) {
            log(QString("Ошибка чтения из строки: %1").arg(e.what()));
        }
    }

    void onSerializeParent() {
        try {
            std::string s = tree.serializeParent();
            inputParent->setText(QString::fromStdString(s));
            log(QString("Сериализация (узел-родитель):\n%1").arg(QString::fromStdString(s)));
        } catch (const std::exception& e) {
            log(QString("Ошибка сериализации (узел-родитель): %1").arg(e.what()));
        }
    }

    void onDeserializeParent() {
        try {
            std::string s = inputParent->text().toStdString();
            if (s.empty()) {
                log("Ошибка: строка пуста.");
                return;
            }
            tree = BinaryTree<int>::deserializeParent(s);
            log("Дерево прочитано из формата «узел-родитель».");
            redrawTree();
        } catch (const std::exception& e) {
            log(QString("Ошибка чтения (узел-родитель): %1").arg(e.what()));
        }
    }

    void onFindByPath() {
        try {
            QString path = inputPath->text();
            const int& val = tree.findByPath(path.toStdString());
            log(QString("Поиск по пути '%1': найдено значение %2").arg(path).arg(val));
        } catch (const std::exception& e) {
            log(QString("Ошибка поиска по пути: %1").arg(e.what()));
        }
    }

    void onExtractSubtree() {
        bool ok;
        int target = inputExtract->text().toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "Ошибка", "Введите целое число!");
            return;
        }
        try {
            tree = tree.extractSubtree(target);
            log(QString("Извлечено поддерево с корнем %1. Текущее дерево заменено.").arg(target));
            redrawTree();
        } catch (const std::exception& e) {
            log(QString("Ошибка извлечения поддерева: %1").arg(e.what()));
        }
    }

    void onMap() {
        try {
            auto newTree = tree.map<int>([](int x) { return x * 2; });
            tree = newTree;
            log("Выполнен Map: все элементы умножены на 2.");
            redrawTree();
        } catch (const std::exception& e) {
            log(QString("Ошибка Map: %1").arg(e.what()));
        }
    }

    void onWhere() {
        try {
            auto newTree = tree.where([](const int& x) { return x > 5; });
            tree = newTree;
            log("Выполнен Where: оставлены элементы > 5.");
            redrawTree();
        } catch (const std::exception& e) {
            log(QString("Ошибка Where: %1").arg(e.what()));
        }
    }

    void onBalance() {
        tree.balance();
        log("Дерево сбалансировано (пересборка из середины).");
        redrawTree();
    }

private:
    BinaryTree<int> tree;

    QLineEdit* inputValue;
    QLineEdit* inputRemove;
    QLineEdit* inputDeserialize;
    QLineEdit* inputParent;
    QLineEdit* inputPath;
    QLineEdit* inputExtract;

    QPushButton* btnInsert;
    QPushButton* btnRemove;
    QPushButton* btnGenerate;
    QPushButton* btnClear;
    QPushButton* btnTraverse;
    QPushButton* btnSerialize;
    QPushButton* btnDeserialize;
    QPushButton* btnSerializeParent;
    QPushButton* btnDeserializeParent;
    QPushButton* btnFindByPath;
    QPushButton* btnExtract;
    QPushButton* btnMap;
    QPushButton* btnWhere;
    QPushButton* btnBalance;

    QComboBox* comboTraversal;
    QTextEdit* textLog;
    QGraphicsScene* scene;
    QGraphicsView* view;

    void log(const QString& msg) {
        textLog->append(msg + "\n");
    }

    void redrawTree() {
        scene->clear();
        if (tree.empty()) return;

        std::function<qreal(Node<int>*, qreal, qreal, qreal)> drawNode =
            [&](Node<int>* node, qreal x, qreal y, qreal xOffset) -> qreal {
            if (!node) return 0;

            qreal leftWidth = 0;
            qreal rightWidth = 0;

            if (node->left) {
                leftWidth = drawNode(node->left, x - xOffset, y + 80, xOffset / 1.5);
            }
            if (node->right) {
                rightWidth = drawNode(node->right, x + xOffset, y + 80, xOffset / 1.5);
            }

            if (node->left) {
                scene->addLine(x, y, x - xOffset, y + 80, QPen(Qt::darkGray));
            }
            if (node->right) {
                scene->addLine(x, y, x + xOffset, y + 80, QPen(Qt::darkGray));
            }

            auto* item = new TreeNodeItem(QString::number(node->value), x, y);
            scene->addItem(item);

            return leftWidth + rightWidth + 50;
        };

        drawNode(tree.root(), 0, 0, 200);

        scene->setSceneRect(scene->itemsBoundingRect());
        view->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    MainWindow window;
    window.show();
    return app.exec();
}

#include "main.moc"

