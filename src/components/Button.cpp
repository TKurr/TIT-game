#include "components/Button.hpp"
#include "pages/Page.hpp"

Button::Button(sf::RenderWindow &window,
               sf::Font &font,
               const std::string &text,
               sf::Vector2f position,
               sf::Vector2f size,
               sf::Color color)
    : Component(window, font), VisualComponent(window, font, position, size, color)
{
    shape.setSize(size);
    shape.setFillColor(baseColor);
    shape.setPosition(position);

    label.setFont(font);
    label.setString(text);
    label.setCharacterSize(18);
    int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;
    if (brightness > 127)
        label.setFillColor(sf::Color::Black);
    else
        label.setFillColor(sf::Color::White);
    sf::FloatRect textBounds = label.getLocalBounds();
    label.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
    label.setPosition(position + size / 2.f);
    wrapLabel();
    sf::FloatRect tb = label.getLocalBounds();
    label.setOrigin(tb.left + tb.width / 2, tb.top + tb.height / 2);
    label.setPosition(originalPosition + originalSize / 2.f);
}

void Button::draw()
{
    this->window.draw(shape);
    this->window.draw(label);
}

void Button::setOnFocus(std::function<void()> callback)
{
    onFocusCallback = std::move(callback);
}

void Button::setOnBlur(std::function<void()> callback)
{
    onBlurCallback = std::move(callback);
}

void Button::setOnHover(std::function<void()> callback)
{
    onHoverCallback = std::move(callback);
}

void Button::setOnClick(std::function<void()> callback)
{
    onClickCallback = std::move(callback);
}

void Button::onFocus()
{
    focused = true;

    auto clamp = [](int val)
    { return std::max(0, std::min(255, val)); };

    int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;

    sf::Color focusOutlineColor;
    if (brightness < 101)
    {
        focusOutlineColor = sf::Color(
            clamp(baseColor.r + 100),
            clamp(baseColor.g + 100),
            clamp(baseColor.b + 100),
            baseColor.a);
    }
    else
    {
        focusOutlineColor = sf::Color(
            clamp(baseColor.r - 100),
            clamp(baseColor.g - 100),
            clamp(baseColor.b - 100),
            baseColor.a);
    }

    shape.setOutlineColor(focusOutlineColor);
    shape.setOutlineThickness(2.f);

    if (onFocusCallback)
        onFocusCallback();
}

void Button::onBlur()
{
    focused = false;
    shape.setOutlineColor(sf::Color::Transparent);
    shape.setOutlineThickness(0.f);
    if (onBlurCallback)
        onBlurCallback();
}

void Button::onHover()
{
    auto clamp = [](int val)
    { return std::max(0, std::min(255, val)); };
    int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;

    sf::Color hoverColor;
    if (brightness < 101)
    {
        hoverColor = sf::Color(
            clamp(baseColor.r + 30),
            clamp(baseColor.g + 30),
            clamp(baseColor.b + 30),
            baseColor.a);
    }
    else
    {
        hoverColor = sf::Color(
            clamp(baseColor.r - 30),
            clamp(baseColor.g - 30),
            clamp(baseColor.b - 30),
            baseColor.a);
    }

    shape.setFillColor(hoverColor);

    sf::Vector2f enlargedSize = originalSize + sf::Vector2f{4.f, 4.f};
    shape.setSize(enlargedSize);
    shape.setPosition(originalPosition - sf::Vector2f{2.f, 2.f});

    label.setCharacterSize(19);
    sf::FloatRect textBounds = label.getLocalBounds();
    label.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
    label.setPosition(originalPosition + originalSize / 2.f);

    if (onHoverCallback)
        onHoverCallback();
}

void Button::onClick()
{
    if (onClickCallback)
        onClickCallback();
}

sf::FloatRect Button::getBounds() const
{
    return shape.getGlobalBounds();
}

bool Button::isMouseOver() const
{
    sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition(window));
    return shape.getGlobalBounds().contains(mousePos);
}

void Button::handleEvent(const sf::Event &e)
{
    if (e.type == sf::Event::MouseButtonPressed &&
        e.mouseButton.button == sf::Mouse::Left)
    {
        if (isMouseOver())
        {
            if (page)
                page->setFocus(this);

            onClick();
        }
        else if (page && page->getFocus() == this)
        {
            page->clearFocus();
        }
    }
}

void Button::update()
{
    if (isMouseOver())
    {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && focused)
        {
            sf::Vector2f enlargedSize = originalSize + sf::Vector2f{2.f, 2.f};
            shape.setSize(enlargedSize);
            shape.setPosition(originalPosition - sf::Vector2f{1.f, 1.f});
            label.setCharacterSize(19);
            sf::FloatRect textBounds = label.getLocalBounds();
            label.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
            label.setPosition(originalPosition + originalSize / 2.f);

            auto clamp = [](int val)
            { return std::max(0, std::min(255, val)); };
            int brightness = (baseColor.r + baseColor.g + baseColor.b) / 3;

            sf::Color clickColor;
            if (brightness < 101)
            {
                clickColor = sf::Color(
                    clamp(baseColor.r + 60),
                    clamp(baseColor.g + 60),
                    clamp(baseColor.b + 60),
                    baseColor.a);
            }
            else
            {
                clickColor = sf::Color(
                    clamp(baseColor.r - 60),
                    clamp(baseColor.g - 60),
                    clamp(baseColor.b - 60),
                    baseColor.a);
            }

            shape.setFillColor(clickColor);
        }
        else
        {
            onHover();
        }
    }
    else
    {
        resetShape();
    }

    bool currentlyFocused = (page && page->getFocus() == this);
    if (currentlyFocused && !focused)
        onFocus();
    else if (!currentlyFocused && focused)
        onBlur();
}

void Button::resetShape()
{
    shape.setSize(originalSize);
    shape.setPosition(originalPosition);
    shape.setFillColor(baseColor);
    shape.setOutlineThickness(focused ? 2.f : 0.f);
    shape.setOutlineColor(focused ? shape.getOutlineColor() : sf::Color::Transparent);

    label.setCharacterSize(18);
    sf::FloatRect textBounds = label.getLocalBounds();
    label.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
    label.setPosition(originalPosition + originalSize / 2.f);
}

void Button::setText(std::string text)
{
    label.setString(text);
    wrapLabel();

    // recenter after wrap
    sf::FloatRect b = label.getLocalBounds();
    label.setOrigin(b.left + b.width / 2, b.top + b.height / 2);
    label.setPosition(originalPosition + originalSize / 2.f);
}

void Button::wrapLabel()
{
    std::string raw = label.getString();
    if (raw.empty())
        return;

    sf::Text temp("", font, label.getCharacterSize());
    temp.setLetterSpacing(label.getLetterSpacing());
    temp.setStyle(label.getStyle());

    float maxWidth = shape.getSize().x - 2.f * padding;
    std::string wrappedResult;

    std::istringstream paragraphStream(raw);
    std::string logicalLine;

    // read each existing line, preserving '\n'
    while (std::getline(paragraphStream, logicalLine))
    {
        std::istringstream wordStream(logicalLine);
        std::string word, currentLine;

        while (wordStream >> word)
        {
            std::string test = currentLine.empty() ? word : currentLine + " " + word;
            temp.setString(test);

            if (temp.getLocalBounds().width <= maxWidth)
                currentLine = std::move(test);
            else
            {
                if (!wrappedResult.empty())
                    wrappedResult += '\n';
                wrappedResult += currentLine;
                currentLine = word;
            }
        }
        if (!currentLine.empty())
        {
            if (!wrappedResult.empty())
                wrappedResult += '\n';
            wrappedResult += currentLine;
        }

        // add the original newline *except* after the last paragraph
        if (!paragraphStream.eof())
            wrappedResult += '\n';
    }

    label.setString(wrappedResult);
    label.setPosition(shape.getPosition() + sf::Vector2f{padding, padding});
}