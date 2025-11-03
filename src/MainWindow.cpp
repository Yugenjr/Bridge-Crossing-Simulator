#include "../include/MainWindow.h"
#include <QtWidgets/QApplication>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QHeaderView>
#include <QtCore/QTimer>
#include <QtGui/QPalette>
#include <QtCore/QPropertyAnimation>
#include <QtCore/QEasingCurve>

// BridgeWidget Implementation
BridgeWidget::BridgeWidget(QWidget* parent)
    : QWidget(parent), currentStepIndex(0), isAnimating(false), 
      animationProgress(0.0), torchAnimating(false) {
    
    setMinimumSize(800, 400);
    setStyleSheet("background-color: #87CEEB;"); // Sky blue background
    
    // Setup animation timer
    animationTimer = new QTimer(this);
    connect(animationTimer, &QTimer::timeout, this, &BridgeWidget::animationTick);
}

void BridgeWidget::setBridge(std::shared_ptr<Bridge> bridge) {
    this->bridge = bridge;
    update(); // Trigger repaint
}

void BridgeWidget::setSolution(const Solution& solution) {
    this->currentSolution = solution;
    currentStepIndex = 0;
    update();
}

void BridgeWidget::startAnimation() {
    if (currentSolution.steps.empty() || !bridge) {
        return;
    }
    
    isAnimating = true;
    animationProgress = 0.0;
    animationTimer->start(50); // 20 FPS
}

void BridgeWidget::stopAnimation() {
    isAnimating = false;
    animationTimer->stop();
    animationProgress = 0.0;
    animatingPersons.clear();
    torchAnimating = false;
    update();
}

void BridgeWidget::resetAnimation() {
    currentStepIndex = 0;
    animationProgress = 0.0;
    animatingPersons.clear();
    torchAnimating = false;
    isAnimating = false;
    animationTimer->stop();
    
    // Reset bridge state
    if (bridge) {
        bridge->reset();
    }
    
    update();
}

void BridgeWidget::animationTick() {
    if (!isAnimating || currentStepIndex >= currentSolution.steps.size()) {
        stopAnimation();
        emit animationFinished();
        return;
    }
    
    animationProgress += 0.02; // Animation speed
    
    if (animationProgress >= 1.0) {
        // Complete current step
        const auto& step = currentSolution.steps[currentStepIndex];
        
        // Move people in the bridge model
        if (step.personIds.size() == 1) {
            bridge->movePerson(step.personIds[0]);
        } else if (step.personIds.size() == 2) {
            bridge->moveTwoPeople(step.personIds[0], step.personIds[1]);
        }
        
        emit stepCompleted(currentStepIndex);
        
        currentStepIndex++;
        animationProgress = 0.0;
        animatingPersons.clear();
        torchAnimating = false;
        
        // Pause between steps
        animationTimer->stop();
        QTimer::singleShot(1000, this, [this]() {
            if (isAnimating && currentStepIndex < currentSolution.steps.size()) {
                // Setup next step
                const auto& nextStep = currentSolution.steps[currentStepIndex];
                animatingPersons = nextStep.personIds;
                torchAnimating = true;
                animationTimer->start(50);
            } else if (currentStepIndex >= currentSolution.steps.size()) {
                stopAnimation();
                emit animationFinished();
            }
        });
    }
    
    update();
}

void BridgeWidget::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Draw background
    painter.fillRect(rect(), QColor(135, 206, 235)); // Sky blue
    
    if (!bridge) {
        return;
    }
    
    drawBridge(painter);
    
    // Draw people on left side
    auto leftPeople = bridge->getPeopleOnLeftSide();
    for (size_t i = 0; i < leftPeople.size(); i++) {
        bool isAnimating = std::find(animatingPersons.begin(), animatingPersons.end(), 
                                   leftPeople[i]->getId()) != animatingPersons.end();
        QPoint pos = getPersonPosition(leftPeople[i], i);
        
        if (isAnimating && this->isAnimating) {
            // Interpolate position during animation
            int targetX = bridge->isTorchOnLeftSide() ? width() - 150 : 150;
            pos.setX(pos.x() + (targetX - pos.x()) * animationProgress);
        }
        
        drawPerson(painter, pos.x(), pos.y(), leftPeople[i], isAnimating);
    }
    
    // Draw people on right side
    auto rightPeople = bridge->getPeopleOnRightSide();
    for (size_t i = 0; i < rightPeople.size(); i++) {
        bool isAnimating = std::find(animatingPersons.begin(), animatingPersons.end(), 
                                   rightPeople[i]->getId()) != animatingPersons.end();
        QPoint pos = getPersonPosition(rightPeople[i], i);
        
        if (isAnimating && this->isAnimating) {
            // Interpolate position during animation
            int targetX = bridge->isTorchOnLeftSide() ? 150 : width() - 150;
            pos.setX(pos.x() + (targetX - pos.x()) * animationProgress);
        }
        
        drawPerson(painter, pos.x(), pos.y(), rightPeople[i], isAnimating);
    }
    
    // Draw torch
    int torchX = bridge->isTorchOnLeftSide() ? 150 : width() - 150;
    if (torchAnimating && this->isAnimating) {
        int targetX = bridge->isTorchOnLeftSide() ? width() - 150 : 150;
        torchX = torchX + (targetX - torchX) * animationProgress;
    }
    drawTorch(painter, torchX, height() / 2 + 40);
}

void BridgeWidget::drawPerson(QPainter& painter, int x, int y, std::shared_ptr<Person> person, bool isSelected) {
    // Draw person as a circle with label
    painter.setBrush(isSelected ? QColor(255, 255, 0) : QColor(100, 150, 255));
    painter.setPen(QPen(Qt::black, 2));
    painter.drawEllipse(x - 20, y - 20, 40, 40);
    
    // Draw person label
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    QString label = QString::fromStdString(person->getName());
    painter.drawText(x - 10, y + 5, label);
    
    // Draw crossing time below
    painter.setFont(QFont("Arial", 8));
    QString timeText = QString("(%1 min)").arg(person->getCrossingTime());
    painter.drawText(x - 20, y + 40, timeText);
}

void BridgeWidget::drawTorch(QPainter& painter, int x, int y) {
    // Draw torch as a yellow flame
    painter.setBrush(QColor(255, 165, 0)); // Orange
    painter.setPen(QPen(Qt::red, 2));
    
    // Torch handle
    painter.drawRect(x - 3, y, 6, 30);
    
    // Flame
    painter.setBrush(QColor(255, 255, 0)); // Yellow
    painter.drawEllipse(x - 8, y - 15, 16, 20);
    
    // Inner flame
    painter.setBrush(QColor(255, 200, 0));
    painter.drawEllipse(x - 5, y - 10, 10, 15);
}

void BridgeWidget::drawBridge(QPainter& painter) {
    // Draw bridge structure
    painter.setBrush(QColor(139, 69, 19)); // Brown
    painter.setPen(QPen(Qt::black, 3));
    
    int bridgeY = height() / 2;
    int bridgeWidth = width() - 300;
    int bridgeX = 150;
    
    // Bridge deck
    painter.drawRect(bridgeX, bridgeY, bridgeWidth, 20);
    
    // Bridge supports
    for (int i = 0; i < 5; i++) {
        int supportX = bridgeX + (bridgeWidth * i / 4);
        painter.drawLine(supportX, bridgeY, supportX, bridgeY + 60);
    }
    
    // Side labels
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 14, QFont::Bold));
    painter.drawText(50, bridgeY - 20, "Left Side");
    painter.drawText(width() - 120, bridgeY - 20, "Right Side");
    
    // Draw water under bridge
    painter.setBrush(QColor(0, 100, 200, 100));
    painter.setPen(Qt::NoPen);
    painter.drawRect(bridgeX, bridgeY + 20, bridgeWidth, height() - bridgeY - 20);
}

QPoint BridgeWidget::getPersonPosition(std::shared_ptr<Person> person, int sideIndex) {
    int y = height() / 2 - 60 + (sideIndex * 80);
    int x;
    
    if (person->getIsOnLeftSide()) {
        x = 80;
    } else {
        x = width() - 80;
    }
    
    return QPoint(x, y);
}

// MainWindow Implementation
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), bridge(std::make_shared<Bridge>()), animationSpeed(2000) {
    
    setWindowTitle("Bridge and Torch Problem Simulator");
    setMinimumSize(1200, 800);
    
    // Initialize UI
    initializeUI();
    
    // Setup animation timer
    stepTimer = new QTimer(this);
    stepTimer->setSingleShot(true);
    
    // Initialize with default values
    onNumPeopleChanged(2);
}

MainWindow::~MainWindow() {
    // Cleanup handled by Qt's parent-child relationship
}

void MainWindow::initializeUI() {
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    topLayout = new QHBoxLayout();
    
    leftLayout = new QVBoxLayout();
    rightLayout = new QVBoxLayout();
    
    // Setup different sections
    setupInputControls();
    setupAnimationControls();
    setupInformationDisplay();
    
    // Create bridge widget
    bridgeWidget = new BridgeWidget(this);
    connect(bridgeWidget, &BridgeWidget::stepCompleted, this, &MainWindow::onStepCompleted);
    connect(bridgeWidget, &BridgeWidget::animationFinished, this, &MainWindow::onAnimationFinished);
    
    // Layout arrangement
    leftLayout->addWidget(inputGroup);
    leftLayout->addWidget(controlGroup);
    leftLayout->addWidget(infoGroup);
    leftLayout->addStretch();
    
    rightLayout->addWidget(bridgeWidget);
    
    topLayout->addLayout(leftLayout, 1);
    topLayout->addLayout(rightLayout, 2);
    
    mainLayout->addLayout(topLayout);
    
    // Set initial state
    setAnimationControlsEnabled(false);
}

void MainWindow::setupInputControls() {
    inputGroup = new QGroupBox("Problem Setup", this);
    inputLayout = new QGridLayout(inputGroup);
    
    // Number of people selector
    inputLayout->addWidget(new QLabel("Number of People:"), 0, 0);
    numPeopleSpinBox = new QSpinBox();
    numPeopleSpinBox->setRange(1, 4);
    numPeopleSpinBox->setValue(2);
    connect(numPeopleSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MainWindow::onNumPeopleChanged);
    inputLayout->addWidget(numPeopleSpinBox, 0, 1);
    
    // Generate solution button
    generateSolutionButton = new QPushButton("Generate Solution");
    connect(generateSolutionButton, &QPushButton::clicked, this, &MainWindow::onGenerateSolution);
    inputLayout->addWidget(generateSolutionButton, 0, 2);
    
    // Reset button
    resetButton = new QPushButton("Reset");
    connect(resetButton, &QPushButton::clicked, this, &MainWindow::onReset);
    inputLayout->addWidget(resetButton, 0, 3);
    
    // This will be populated by updateInputControls()
}

void MainWindow::setupAnimationControls() {
    controlGroup = new QGroupBox("Animation Controls", this);
    controlLayout = new QHBoxLayout(controlGroup);
    
    startButton = new QPushButton("Start");
    connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartAnimation);
    controlLayout->addWidget(startButton);
    
    pauseButton = new QPushButton("Pause");
    connect(pauseButton, &QPushButton::clicked, this, &MainWindow::onPauseAnimation);
    controlLayout->addWidget(pauseButton);
    
    stopButton = new QPushButton("Stop");
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::onStopAnimation);
    controlLayout->addWidget(stopButton);
    
    controlLayout->addWidget(new QLabel("Speed:"));
    speedSlider = new QSlider(Qt::Horizontal);
    speedSlider->setRange(1, 10);
    speedSlider->setValue(5);
    connect(speedSlider, &QSlider::valueChanged, this, &MainWindow::onSpeedChanged);
    controlLayout->addWidget(speedSlider);
    
    speedLabel = new QLabel("5");
    controlLayout->addWidget(speedLabel);
}

void MainWindow::setupInformationDisplay() {
    infoGroup = new QGroupBox("Solution Information", this);
    infoLayout = new QVBoxLayout(infoGroup);
    
    totalTimeLabel = new QLabel("Total Time: -");
    totalTimeLabel->setFont(QFont("Arial", 12, QFont::Bold));
    infoLayout->addWidget(totalTimeLabel);
    
    currentStepLabel = new QLabel("Current Step: -");
    infoLayout->addWidget(currentStepLabel);
    
    progressBar = new QProgressBar();
    progressBar->setVisible(false);
    infoLayout->addWidget(progressBar);
    
    infoLayout->addWidget(new QLabel("Crossing Steps:"));
    stepsTextEdit = new QTextEdit();
    stepsTextEdit->setMaximumHeight(200);
    stepsTextEdit->setReadOnly(true);
    infoLayout->addWidget(stepsTextEdit);
}

void MainWindow::onNumPeopleChanged(int numPeople) {
    updateInputControls();
    setAnimationControlsEnabled(false);
    currentSolution = Solution(); // Clear current solution
    updateInformationDisplay();
}

void MainWindow::updateInputControls() {
    // Clear existing person input controls
    for (auto spinBox : timeSpinBoxes) {
        inputLayout->removeWidget(spinBox);
        delete spinBox;
    }
    for (auto label : personLabels) {
        inputLayout->removeWidget(label);
        delete label;
    }
    timeSpinBoxes.clear();
    personLabels.clear();
    
    // Create new person input controls
    int numPeople = numPeopleSpinBox->value();
    for (int i = 0; i < numPeople; i++) {
        QString labelText = QString("Person %1 Time (min):").arg(char('A' + i));
        QLabel* label = new QLabel(labelText);
        personLabels.push_back(label);
        inputLayout->addWidget(label, i + 2, 0);
        
        QSpinBox* spinBox = new QSpinBox();
        spinBox->setRange(1, 99);
        spinBox->setValue((i + 1) * 2); // Default values: 2, 4, 6, 8
        timeSpinBoxes.push_back(spinBox);
        inputLayout->addWidget(spinBox, i + 2, 1);
    }
}

void MainWindow::onGenerateSolution() {
    if (!validateInputs()) {
        QMessageBox::warning(this, "Invalid Input", 
                           "Please enter valid crossing times for all people.");
        return;
    }
    
    createBridgeFromInputs();
    
    // Generate solution
    currentSolution = BridgeSolver::findOptimalSolution(*bridge);
    
    if (currentSolution.steps.empty()) {
        QMessageBox::information(this, "No Solution", 
                               "Could not generate a solution for the given input.");
        return;
    }
    
    // Update displays
    bridgeWidget->setBridge(bridge);
    bridgeWidget->setSolution(currentSolution);
    updateInformationDisplay();
    setAnimationControlsEnabled(true);
}

void MainWindow::onReset() {
    // Reset bridge state
    if (bridge) {
        bridge->reset();
    }
    
    // Reset animation
    bridgeWidget->resetAnimation();
    
    // Reset UI state
    currentSolution = Solution();
    updateInformationDisplay();
    setAnimationControlsEnabled(false);
    
    progressBar->setVisible(false);
    currentStepLabel->setText("Current Step: -");
}

void MainWindow::onStartAnimation() {
    if (currentSolution.steps.empty()) {
        QMessageBox::information(this, "No Solution", 
                               "Please generate a solution first.");
        return;
    }
    
    // Reset bridge to initial state
    bridge->reset();
    bridgeWidget->setBridge(bridge);
    
    // Start animation
    bridgeWidget->startAnimation();
    
    // Update UI
    progressBar->setVisible(true);
    progressBar->setMaximum(currentSolution.steps.size());
    progressBar->setValue(0);
    
    startButton->setEnabled(false);
    pauseButton->setEnabled(true);
    stopButton->setEnabled(true);
}

void MainWindow::onPauseAnimation() {
    bridgeWidget->stopAnimation();
    
    startButton->setEnabled(true);
    pauseButton->setEnabled(false);
}

void MainWindow::onStopAnimation() {
    bridgeWidget->resetAnimation();
    onReset();
    
    startButton->setEnabled(true);
    pauseButton->setEnabled(false);
    stopButton->setEnabled(false);
}

void MainWindow::onSpeedChanged(int speed) {
    speedLabel->setText(QString::number(speed));
    animationSpeed = 3000 - (speed * 250); // Convert to milliseconds (faster = shorter delay)
}

void MainWindow::onStepCompleted(int stepIndex) {
    progressBar->setValue(stepIndex + 1);
    
    if (stepIndex < currentSolution.steps.size()) {
        const auto& step = currentSolution.steps[stepIndex];
        currentStepLabel->setText(QString("Completed: %1").arg(QString::fromStdString(step.description)));
    }
}

void MainWindow::onAnimationFinished() {
    progressBar->setValue(currentSolution.steps.size());
    currentStepLabel->setText("Animation Complete!");
    
    startButton->setEnabled(true);
    pauseButton->setEnabled(false);
    stopButton->setEnabled(false);
    
    QMessageBox::information(this, "Animation Complete", 
                           QString("All people have successfully crossed the bridge!\n"
                                 "Total time: %1 minutes").arg(currentSolution.totalTime));
}

bool MainWindow::validateInputs() {
    if (timeSpinBoxes.empty()) {
        return false;
    }
    
    for (const auto& spinBox : timeSpinBoxes) {
        if (spinBox->value() <= 0) {
            return false;
        }
    }
    
    return true;
}

void MainWindow::createBridgeFromInputs() {
    bridge->clearPeople();
    
    for (size_t i = 0; i < timeSpinBoxes.size(); i++) {
        QString name = QString("Person %1").arg(char('A' + i));
        int time = timeSpinBoxes[i]->value();
        
        auto person = std::make_shared<Person>(i, name.toStdString(), time);
        bridge->addPerson(person);
    }
}

void MainWindow::updateInformationDisplay() {
    if (currentSolution.steps.empty()) {
        totalTimeLabel->setText("Total Time: -");
        stepsTextEdit->clear();
        return;
    }
    
    totalTimeLabel->setText(QString("Total Time: %1 minutes").arg(currentSolution.totalTime));
    updateStepsDisplay();
}

void MainWindow::updateStepsDisplay() {
    stepsTextEdit->clear();
    
    for (size_t i = 0; i < currentSolution.steps.size(); i++) {
        const auto& step = currentSolution.steps[i];
        QString stepText = QString("Step %1: %2 (Time: %3 min)\n")
                          .arg(i + 1)
                          .arg(QString::fromStdString(step.description))
                          .arg(step.stepTime);
        stepsTextEdit->append(stepText);
    }
}

void MainWindow::setAnimationControlsEnabled(bool enabled) {
    startButton->setEnabled(enabled);
    pauseButton->setEnabled(false);
    stopButton->setEnabled(false);
    speedSlider->setEnabled(enabled);
}

#include "MainWindow.moc"