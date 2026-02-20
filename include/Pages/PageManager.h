#pragma once

#include "Page.h"
#include "../Animation/AnimationHelper.h"
#include <memory>
#include <unordered_map>
#include <string>

class PageManager
{
public:
    PageManager();

    void RegisterPage(const std::string& name, std::shared_ptr<Page> page);
    void NavigateTo(const std::string& pageName);
    std::shared_ptr<Page> GetCurrentPage() const;
    winrt::UIElement GetCurrentContent() const;

    // Animation control
    void SetAnimationsEnabled(bool enabled);
    bool AreAnimationsEnabled() const;

private:
    std::unordered_map<std::string, std::shared_ptr<Page>> m_pages;
    std::shared_ptr<Page> m_currentPage = nullptr;
    std::string m_currentPageName;
    bool m_animationsEnabled = true;
};
