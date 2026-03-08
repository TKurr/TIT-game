#include "components/TextBox.hpp"
#include <sstream>

TextBox::TextBox(sf::RenderWindow &window,
                 sf::Font &font,
                 const std::string &text,
                 sf::Vector2f position,
                 sf::Vector2f size,
                 int charSize,
                 sf::Color backgroundColor,
                 sf::Color fillColor,
                 bool bold)

    : Component(window, font), VisualComponent(window, font, position, size, backgroundColor)
{
    shape.setPosition(position);
    shape.setSize(size);
    shape.setFillColor(backgroundColor);

    displayedText.setFont(font);
    displayedText.setString(text);
    displayedText.setCharacterSize(charSize);
    displayedText.setFillColor(fillColor);
    displayedText.setPosition(position.x + 10.f, position.y + 10.f);
    if (bold)
    {
        displayedText.setOutlineThickness(1.f);
        displayedText.setOutlineColor(fillColor);
    }
    wrapText();
}

void TextBox::setText(const std::string &text)
{
    displayedText.setString(text);
    wrapText();
}

void TextBox::setTextColor(const sf::Color &color)
{
    displayedText.setFillColor(color);
}

void TextBox::setBackgroundColor(const sf::Color &color)
{
    shape.setFillColor(color);
}

void TextBox::handleEvent(const sf::Event &e)
{
}

void TextBox::update()
{
}

void TextBox::draw()
{
    window.draw(shape);
    window.draw(displayedText);
}

void TextBox::setFontSize(int size)
{
    displayedText.setCharacterSize(size);
    wrapText();
}

void TextBox::setSize(sf::Vector2f size)
{
    VisualComponent::setSize(size);
    wrapText();
}

void TextBox::wrapText()
{
    std::string raw = displayedText.getString();
    if (raw.empty())
        return;

    sf::Text temp("", font, displayedText.getCharacterSize());
    temp.setLetterSpacing(displayedText.getLetterSpacing());
    temp.setStyle(displayedText.getStyle());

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

    displayedText.setString(wrappedResult);
    displayedText.setPosition(shape.getPosition() + sf::Vector2f{padding, padding});
}