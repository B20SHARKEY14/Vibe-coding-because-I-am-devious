#include "pch.h"
#include "../include/MainWindow.h"
#include "../include/Pages/PageManager.h"
#include "../include/Pages/WelcomePage.h"
#include "../include/Pages/LoginPage.h"
#include "../include/Pages/ErrorPage.h"
#include "../include/Pages/SuccessPage.h"
#include "../include/Pages/DashboardPage.h"
#include "../include/Pages/SettingsPage.h"
#include "../include/Animation/AnimationHelper.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace BB::Animation;

MainWindow::MainWindow()
{
    InitializeWindow();
    SetupPages();
    SetupUI();
}

MainWindow::~MainWindow()
{
}

void MainWindow::InitializeWindow()
{
    m_window = Window();
    m_window.Title(L"BB-authenticator v1.0.0");
    
    // Set window size
    auto appWindow = m_window.AppWindow();
    appWindow.ResizeClient({ 900, 700 });
    
    // Close button behavior
    m_window.ExtendsContentIntoTitleBar(false);
}

void MainWindow::SetupPages()
{
    m_pageManager = std::make_shared<PageManager>();

    // Create Welcome Page
    auto welcomePage = std::make_shared<WelcomePage>();
    welcomePage->SetOnContinueClick([this]()
    {
        NavigateToPage("login");
    });
    m_pageManager->RegisterPage("welcome", welcomePage);

    // Create Login Page
    auto loginPage = std::make_shared<LoginPage>();
    loginPage->SetOnLoginClick([this](const std::string& username, const std::string& password)  // OPTIMIZED: Use const references
    {
        auto successPage = dynamic_cast<SuccessPage*>(m_pageManager->GetCurrentPage().get());
        // Will be done properly in the actual flow
        NavigateToPage("success");
    });
    loginPage->SetOnErrorNavigate([this]()
    {
        NavigateToPage("error");
    });
    m_pageManager->RegisterPage("login", loginPage);

    // Create Error Page
    auto errorPage = std::make_shared<ErrorPage>();
    errorPage->SetOnReturnClick([this]()
    {
        NavigateToPage("login");
    });
    m_pageManager->RegisterPage("error", errorPage);

    // Create Success Page
    auto successPage = std::make_shared<SuccessPage>();
    successPage->SetUsername("User");
    successPage->SetOnContinueClick([this]()
    {
        // Navigate to dashboard
        NavigateToPage("dashboard");
    });
    m_pageManager->RegisterPage("success", successPage);

    // Create Dashboard Page
    auto dashboardPage = std::make_shared<DashboardPage>();
    dashboardPage->SetUsername("User");
    dashboardPage->SetOnSettingsClick([this]()
    {
        NavigateToPage("settings");
    });
    dashboardPage->SetOnLogoutClick([this]()
    {
        NavigateToPage("welcome");
    });
    m_pageManager->RegisterPage("dashboard", dashboardPage);

    // Create Settings Page
    auto settingsPage = std::make_shared<SettingsPage>();
    settingsPage->SetOnBackClick([this]()
    {
        NavigateToPage("dashboard");
    });
    m_pageManager->RegisterPage("settings", settingsPage);

    // Start at welcome page
    m_pageManager->NavigateTo("welcome");
}

void MainWindow::SetupUI()
{
    // Root grid for pages
    m_rootGrid = Grid();
    
    // Add current page content
    if (m_pageManager)
    {
        auto pageContent = m_pageManager->GetCurrentContent();
        m_rootGrid.Children().Append(pageContent);
    }
    
    // Set window content
    m_window.Content(m_rootGrid);
}

void MainWindow::NavigateToPage(const std::string& pageName)
{
    if (m_pageManager)
    {
        m_pageManager->NavigateTo(pageName);
        
        // Update grid content with animation
        m_rootGrid.Children().Clear();
        auto pageContent = m_pageManager->GetCurrentContent();
        if (pageContent)
        {
            // Set initial opacity to 0 for fade-in
            pageContent.Opacity(0.0);
            
            m_rootGrid.Children().Append(pageContent);
            
            // Apply entrance animation if animations are enabled
            if (m_pageManager->AreAnimationsEnabled())
            {
                // Slide in from right with fade
                AnimationHelper::SlideInFromRight(pageContent, 400);
            }
            else
            {
                // Just set to full opacity
                pageContent.Opacity(1.0);
            }
        }
    }
}

winrt::Window MainWindow::GetWindow() const
{
    return m_window;
}
