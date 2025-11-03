#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QSlider>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QTimer>
#include <QtCore/QPropertyAnimation>
#include <QtGui/QPainter>
#include <QtGui/QPixmap>

#include "Bridge.h"
#include "BridgeSolver.h"
#include <memory>

/**
 * @brief Custom widget for drawing the bridge visualization
 */
class BridgeWidget : public QWidget {
    Q_OBJECT

private:
    std::shared_ptr<Bridge> bridge;
    Solution currentSolution;
    int currentStepIndex;
    bool isAnimating;
    QTimer* animationTimer;
    
    // Animation properties
    double animationProgress;
    std::vector<int> animatingPersons;
    bool torchAnimating;

public:
    /**
     * @brief Constructor for BridgeWidget
     * @param parent Parent widget
     */
    explicit BridgeWidget(QWidget* parent = nullptr);

    /**
     * @brief Set the bridge to visualize
     * @param bridge Shared pointer to the bridge
     */
    void setBridge(std::shared_ptr<Bridge> bridge);

    /**
     * @brief Set the solution to animate
     * @param solution The solution containing crossing steps
     */
    void setSolution(const Solution& solution);

    /**
     * @brief Start the animation
     */
    void startAnimation();

    /**
     * @brief Stop the animation
     */
    void stopAnimation();

    /**
     * @brief Reset the animation to the beginning
     */
    void resetAnimation();

    /**
     * @brief Check if animation is currently running
     * @return True if animating, false otherwise
     */
    bool getIsAnimating() const { return isAnimating; }

protected:
    /**
     * @brief Paint event handler for custom drawing
     * @param event Paint event
     */
    void paintEvent(QPaintEvent* event) override;

private slots:
    /**
     * @brief Handle animation timer tick
     */
    void animationTick();

private:
    /**
     * @brief Draw a person at specified position
     * @param painter QPainter object
     * @param x X coordinate
     * @param y Y coordinate
     * @param person Person to draw
     * @param isSelected Whether the person is currently selected/moving
     */
    void drawPerson(QPainter& painter, int x, int y, std::shared_ptr<Person> person, bool isSelected = false);

    /**
     * @brief Draw the torch at specified position
     * @param painter QPainter object
     * @param x X coordinate
     * @param y Y coordinate
     */
    void drawTorch(QPainter& painter, int x, int y);

    /**
     * @brief Draw the bridge structure
     * @param painter QPainter object
     */
    void drawBridge(QPainter& painter);

    /**
     * @brief Get the display position for a person based on their current state
     * @param person Person to get position for
     * @param sideIndex Index of person on their current side
     * @return QPoint representing the position
     */
    QPoint getPersonPosition(std::shared_ptr<Person> person, int sideIndex);

signals:
    /**
     * @brief Signal emitted when animation completes
     */
    void animationFinished();

    /**
     * @brief Signal emitted when a step is completed
     * @param stepIndex Index of completed step
     */
    void stepCompleted(int stepIndex);
};

/**
 * @brief Main window class for the Bridge and Torch Simulator
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    // Core components
    std::shared_ptr<Bridge> bridge;
    Solution currentSolution;

    // UI Components
    QWidget* centralWidget;
    QVBoxLayout* mainLayout;
    QHBoxLayout* topLayout;
    QVBoxLayout* leftLayout;
    QVBoxLayout* rightLayout;

    // Input controls
    QGroupBox* inputGroup;
    QGridLayout* inputLayout;
    QSpinBox* numPeopleSpinBox;
    std::vector<QSpinBox*> timeSpinBoxes;
    std::vector<QLabel*> personLabels;
    QPushButton* generateSolutionButton;
    QPushButton* resetButton;

    // Animation controls
    QGroupBox* controlGroup;
    QHBoxLayout* controlLayout;
    QPushButton* startButton;
    QPushButton* pauseButton;
    QPushButton* stopButton;
    QSlider* speedSlider;
    QLabel* speedLabel;

    // Information display
    QGroupBox* infoGroup;
    QVBoxLayout* infoLayout;
    QLabel* totalTimeLabel;
    QLabel* currentStepLabel;
    QProgressBar* progressBar;
    QTextEdit* stepsTextEdit;

    // Bridge visualization
    BridgeWidget* bridgeWidget;

    // Animation properties
    QTimer* stepTimer;
    int animationSpeed;  // Delay between steps in milliseconds

public:
    /**
     * @brief Constructor for MainWindow
     * @param parent Parent widget
     */
    explicit MainWindow(QWidget* parent = nullptr);

    /**
     * @brief Destructor for MainWindow
     */
    ~MainWindow();

private slots:
    /**
     * @brief Handle change in number of people
     * @param numPeople New number of people
     */
    void onNumPeopleChanged(int numPeople);

    /**
     * @brief Handle generate solution button click
     */
    void onGenerateSolution();

    /**
     * @brief Handle reset button click
     */
    void onReset();

    /**
     * @brief Handle start animation button click
     */
    void onStartAnimation();

    /**
     * @brief Handle pause animation button click
     */
    void onPauseAnimation();

    /**
     * @brief Handle stop animation button click
     */
    void onStopAnimation();

    /**
     * @brief Handle animation speed change
     * @param speed New speed value (1-10)
     */
    void onSpeedChanged(int speed);

    /**
     * @brief Handle animation step completion
     * @param stepIndex Index of completed step
     */
    void onStepCompleted(int stepIndex);

    /**
     * @brief Handle animation finish
     */
    void onAnimationFinished();

private:
    /**
     * @brief Initialize the user interface
     */
    void initializeUI();

    /**
     * @brief Setup input controls for people and times
     */
    void setupInputControls();

    /**
     * @brief Setup animation control buttons
     */
    void setupAnimationControls();

    /**
     * @brief Setup information display area
     */
    void setupInformationDisplay();

    /**
     * @brief Update the input controls based on number of people
     */
    void updateInputControls();

    /**
     * @brief Update the information display with current solution
     */
    void updateInformationDisplay();

    /**
     * @brief Update the steps text display
     */
    void updateStepsDisplay();

    /**
     * @brief Enable or disable animation controls
     * @param enabled Whether to enable the controls
     */
    void setAnimationControlsEnabled(bool enabled);

    /**
     * @brief Validate input values
     * @return True if all inputs are valid, false otherwise
     */
    bool validateInputs();

    /**
     * @brief Create bridge from current input values
     */
    void createBridgeFromInputs();
};

#endif // MAINWINDOW_H