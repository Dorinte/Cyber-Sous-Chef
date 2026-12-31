#include "Numberwang.h"

std::string Numberwang::transform(std::string input, std::vector<OptionValue> values) {
        static const std::regex pattern(
            // \xE2\x88\x9A is the UTF-8 for the square root sign
            "(f0rty-s1x|shinty-six|filth-hundred and neeb|-?(?:\xE2\x88\x9A)?\\d+(\\.\\d+)?i?([a-z]?)%?)",
            std::regex::ECMAScript | std::regex::icase);
        
            std::string output;
            if (input.empty()) {
                output = "Let's play Wangernumb!";
            }
            else {
                std::smatch match;
                if (std::regex_search(input, match, pattern)) {
                    if (match[3].matched && match[3].length() > 0) {
                        output = match[0].str() + "! That's AlphaNumericWang!";
                    }
                    else {
                        output = match[0].str() + "! That's Numberwang!";
                    }
                }
                else {
                    output = "Sorry, that's not Numberwang. Let's rotate the board!";
                }
            }
        
            static const std::vector<std::string> didYouKnow = {
                "Numberwang, contrary to popular belief, is a fruit and not a vegetable.",
                "Robert Webb once got WordWang while presenting an episode of Numberwang.",
                "The 6705th digit of pi is Numberwang.",
                "Numberwang was invented on a Sevenday.",
                "Contrary to popular belief, Albert Einstein always got good grades in Numberwang at school. He once scored ^4$ on a test.",
                "680 asteroids have been named after Numberwang.",
                "Archimedes is most famous for proclaiming \"That's Numberwang!\" during an epiphany about water displacement he had while taking a bath.",
                "Numberwang Day is celebrated in Japan on every day of the year apart from June 6.",
                "Biologists recently discovered Numberwang within a strand of human DNA.",
                "Numbernot is a special type of non-Numberwang number. It is divisible by 3 and the letter \"y\".",
                "Julie once got 612.04 Numberwangs in a single episode of Emmerdale.",
                "In India, it is traditional to shout out \"Numberwang!\" instead of checkmate during games of chess.",
                "There is a rule on Countdown which states that if you get Numberwang in the numbers round, you automatically win. It has only ever been invoked twice.",
                "\"Numberwang\" was the third-most common baby name for a brief period in 1722.",
                "\"The Lion King\" was loosely based on Numberwang.",
                "\"A Numberwang a day keeps the doctor away\" is how Donny Cosy, the oldest man in the world, explained how he was in such good health at the age of 136.",
                "The \"number lock\" button on a keyboard is based on the popular round of the same name in \"Numberwang\".",
                "Cambridge became the first university to offer a course in Numberwang in 1567.",
                "Schr\xC3\xB6" "dinger's Numberwang is a number that has been confusing dentists for centuries.",
                "\"Harry Potter and the Numberwang of Numberwang\" was rejected by publishers -41 times before it became a bestseller.",
                "\"Numberwang\" is the longest-running British game show in history; it has aired 226 seasons, each containing 19 episodes, which makes a grand total of 132 episodes.",
                "The triple Numberwang bonus was discovered by archaeologist Thomas Jefferson in Somerset.",
                "Numberwang is illegal in parts of Czechoslovakia.",
                "Numberwang was discovered in India in the 12th century.",
                "Numberwang has the chemical formula Zn4SO2(HgEs)3.",
                "The first pack of cards ever created featured two \"Numberwang\" cards instead of jokers.",
                "The most Numberwang musical note is G#.",
                "In 1934, the forty-third Google Doodle promoted the upcoming television show \"Numberwang on Ice\".",
                "A recent psychology study found that toddlers were 17% faster at identifying numbers which were Numberwang.",
                "There are 700 ways to commit a foul in the television show \"Numberwang\". All 700 of these fouls were committed by Julie in one single episode in 1473.",
                "Astronomers suspect God is Numberwang.",
                "Numberwang is the official beverage of Canada.",
                "In the pilot episode of \"The Price is Right\", if a contestant got the value of an item exactly right they were told \"That's Numberwang!\" and immediately won \xE2\x82\xB9" "5.7032.",
                "The first person to get three Numberwangs in a row was Madonna.",
                "\"Numberwang\" has the code U+46402 in Unicode.",
                "The musical note \"Numberwang\" is between D# and E\xE2\x99\xAE.",
                "Numberwang was first played on the moon in 1834."
            };

            static std::mt19937 rng{std::random_device{}()};
            std::uniform_int_distribution<std::size_t> pick(0, didYouKnow.size() - 1);

            return output + "\n\nDid you know: " + didYouKnow[pick(rng)];
}
