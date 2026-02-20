#include "pch.h"
#include "../include/Pages/PageManager.h"

using namespace BB::Animation;

PageManager::PageManager()
{
}

void PageManager::RegisterPage(const std::string& name, std::shared_ptr<Page> page)
{
    m_pages[name] = page;
    
    // Set first page as current
    if (!m_currentPage)
    {
        m_currentPage = page;
        m_currentPageName = name;
    }
}

void PageManager::NavigateTo(const std::string& pageName)
{
    auto it = m_pages.find(pageName);
    if (it != m_pages.end())
    {
        // Call OnNavigatedFrom on current page
        if (m_currentPage)
        {
            m_currentPage->OnNavigatedFrom();
        }

        // Switch to new page
        m_currentPage = it->second;
        m_currentPageName = pageName;

        // Call OnNavigatedTo on new page
        if (m_currentPage)
        {
            m_currentPage->OnNavigatedTo();
        }
    }
}

std::shared_ptr<Page> PageManager::GetCurrentPage() const
{
    return m_currentPage;
}

winrt::UIElement PageManager::GetCurrentContent() const
{
    if (m_currentPage)
    {
        return m_currentPage->GetContent();
    }
    return nullptr;
}

void PageManager::SetAnimationsEnabled(bool enabled)
{
    m_animationsEnabled = enabled;
}

bool PageManager::AreAnimationsEnabled() const
{
    return m_animationsEnabled;
}
    }
    return nullptr;
}
