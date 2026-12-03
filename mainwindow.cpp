#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "model.h"
#include <QRegularExpression>
#include <QRegularExpressionValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QRegularExpression rx("^(100|[0-9]|[1-9][0-9])?$");
    ui->lineEditC->setValidator(new QRegularExpressionValidator(rx, this));
    ui->lineEditA->setValidator(new QRegularExpressionValidator(rx, this));
    ui->lineEditB->setValidator(new QRegularExpressionValidator(rx, this));

    model *m_model = new model(this);
    connect(m_model, &model::updateForm, this, [this, m_model]{
        ui->horizontalSliderA->setValue(m_model->getA());
        ui->horizontalSliderB->setValue(m_model->getB());
        ui->horizontalSliderC->setValue(m_model->getC());
    });
    connect(m_model, &model::changed, this, [this](int a, int b, int c) {

        ui->lineEditA->blockSignals(true);
        ui->spinBoxA->blockSignals(true);
        ui->horizontalSliderA->blockSignals(true);

        ui->lineEditB->blockSignals(true);
        ui->spinBoxB->blockSignals(true);
        ui->horizontalSliderB->blockSignals(true);

        ui->lineEditC->blockSignals(true);
        ui->spinBoxC->blockSignals(true);
        ui->horizontalSliderC->blockSignals(true);

        ui->label_4->setText(QString::number(a));
        ui->lineEditA->setText(QString::number(a));
        ui->spinBoxA->setValue(a);

        ui->horizontalSliderA->setValue(a);

        ui->label_5->setText(QString::number(b));
        ui->lineEditB->setText(QString::number(b));
        ui->spinBoxB->setValue(b);

        ui->horizontalSliderB->setValue(b);

        ui->label_6->setText(QString::number(c));
        ui->lineEditC->setText(QString::number(c));
        ui->spinBoxC->setValue(c);

        ui->horizontalSliderC->setValue(c);

        ui->lineEditA->blockSignals(false);
        ui->spinBoxA->blockSignals(false);
        ui->horizontalSliderA->blockSignals(false);

        ui->lineEditB->blockSignals(false);
        ui->spinBoxB->blockSignals(false);
        ui->horizontalSliderB->blockSignals(false);

        ui->lineEditC->blockSignals(false);
        ui->spinBoxC->blockSignals(false);
        ui->horizontalSliderC->blockSignals(false);
    });

    connect(ui->spinBoxA, QOverload<int>::of( &QSpinBox::valueChanged), m_model, [m_model](int val){
        m_model->setA(val);

    });
    connect(ui->horizontalSliderA, &QSlider::valueChanged, m_model, &model::setA);
    connect(ui->lineEditA, &QLineEdit::textChanged, m_model, [m_model](const QString &text) {
        if (!text.isEmpty()) m_model ->setA(text.toInt());
        else{ m_model->setA(0);}
    });

    connect(ui->spinBoxB, &QSpinBox::valueChanged, m_model, [m_model](int val){
        m_model->setB(val);
    });
    connect(ui->horizontalSliderB, &QSlider::valueChanged, m_model, &model::setB);
    connect(ui->lineEditB, &QLineEdit::textChanged, m_model, [m_model](const QString &text) {
        if (!text.isEmpty()){
            m_model->setB(text.toInt());
            qDebug()<<text;
        }
        else m_model->setB(m_model->getB());
    });

    connect(ui->spinBoxC, &QSpinBox::valueChanged, m_model, &model::setC);
    connect(ui->horizontalSliderC, &QSlider::valueChanged, m_model, &model::setC);
    connect(ui->lineEditC, &QLineEdit::textChanged, m_model, [m_model](const QString &text) {
        if (!text.isEmpty()) m_model->setC(text.toInt());
        else m_model->setC(0);
    });
    connect(ui->lineEditC, &QLineEdit::editingFinished, this, [this, m_model](){
        if (ui->lineEditC->text().isEmpty()){
            ui->lineEditC->setText("0");
        }else{
            emit m_model->changed(m_model->getA(), m_model->getB(), m_model->getC());
        }
    });
    connect(ui->lineEditA, &QLineEdit::editingFinished, this, [this, m_model](){
        if (ui->lineEditA->text().isEmpty()){
            ui->lineEditA->setText("0");
        }else{
            emit m_model->changed(m_model->getA(), m_model->getB(), m_model->getC());
        }
    });
    connect(ui->lineEditB, &QLineEdit::editingFinished, this, [this,m_model](){

        if (ui->lineEditB->text().isEmpty()){
            ui->lineEditB->setText(QString::number(m_model->getB()));
        }else{
            emit m_model->changed(m_model->getA(), m_model->getB(), m_model->getC());
        }
    });
    connect(ui->spinBoxA, &QAbstractSpinBox::editingFinished, this, [this,m_model]() {
        emit m_model->changed(m_model->getA(), m_model->getB(), m_model->getC());
    });
    connect(ui->spinBoxB, &QAbstractSpinBox::editingFinished, this, [this,m_model]() {
        emit m_model->changed(m_model->getA(), m_model->getB(), m_model->getC());
    });
    connect(ui->spinBoxC, &QAbstractSpinBox::editingFinished, this, [this,m_model]() {
        emit m_model->changed(m_model->getA(), m_model->getB(), m_model->getC());
    });
    emit m_model->changed(m_model->getA(), m_model->getB(), m_model->getC());
}

MainWindow::~MainWindow()
{
    delete ui;
}
