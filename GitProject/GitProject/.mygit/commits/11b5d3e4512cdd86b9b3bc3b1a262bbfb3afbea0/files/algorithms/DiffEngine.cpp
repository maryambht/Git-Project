#include "DiffEngine.h"

string DiffEngine::createConflict(string oursContent, string theirsContent) {
    string result = "<<<<<<< ours\n";

    result += oursContent;

    if (!oursContent.empty() && oursContent[oursContent.size() - 1] != '\n')
        result += "\n";

    result += "=======\n";
    result += theirsContent;

    if (!theirsContent.empty() && theirsContent[theirsContent.size() - 1] != '\n')
        result += "\n";

    result += ">>>>>>> theirs\n";

    return result;
}

bool DiffEngine::existsConflict(string content) {
    int start = 0;

    while (start < (int)content.size()) {
        size_t end = content.find('\n', start);

        if (end == string::npos)
            end = content.size();

        string line = content.substr(start, end - start);

        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);

        if (line.compare(0, 7, "<<<<<<<") == 0 ||
            line == "=======" ||
            line.compare(0, 7, ">>>>>>>") == 0)
            return true;

        start = (int)end + 1;
    }

    return false;
}