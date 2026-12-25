
#include "DiffEngine.h"

DiffEngine::DiffEngine(ILineMatcher& matcher)
    : matcher(matcher) {
}

string DiffEngine::createConflict(
    string oursContent,
    string theirsContent
) {
    string result = "<<<<<<< ours\n";

    result += oursContent;

    if (!oursContent.empty() &&
        oursContent[oursContent.size() - 1] != '\n')
        result += "\n";

    result += "=======\n";
    result += theirsContent;

    if (!theirsContent.empty() &&
        theirsContent[theirsContent.size() - 1] != '\n')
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

void DiffEngine::splitLines(
    const string& content,
    MyArrayList<string>& lines,
    bool keepNewline
) {
    lines.clear();

    size_t start = 0;

    while (start < content.size()) {
        size_t end = content.find('\n', start);

        if (end == string::npos) {
            lines.add(content.substr(start));
            break;
        }

        lines.add(content.substr(start, end - start + (keepNewline ? 1 : 0)));
        start = end + 1;
    }
}

static LineChange makeChange(LineChange::Type type, const string& line) {
    bool hasNewline = !line.empty() && line[line.size() - 1] == '\n';

    return LineChange(type,
        hasNewline ? line.substr(0, line.size() - 1) : line,
        !hasNewline);
}

void DiffEngine::diffLines(
    const string& oldContent,
    const string& newContent,
    MyArrayList<LineChange>& result
) {
    MyArrayList<string> oldLines;
    MyArrayList<string> newLines;

    // keep '\n' so that a change in the final newline is visible
    splitLines(oldContent, oldLines, true);
    splitLines(newContent, newLines, true);

    MyArrayList<int> match;

    matcher.findMatch(oldLines, newLines, match);

    result.clear();

    int n = oldLines.size();
    int m = newLines.size();

    int i = 0;
    int j = 0;

    while (i < n || j < m) {
        if (i < n && match.get(i) == j) {
            result.add(makeChange(LineChange::UNCHANGED, oldLines.get(i)));

            i++;
            j++;
        }
        else if (i < n && match.get(i) == -1) {
            result.add(makeChange(LineChange::REMOVED, oldLines.get(i)));

            i++;
        }
        else {
            result.add(makeChange(LineChange::ADDED, newLines.get(j)));

            j++;
        }
    }
}

static bool sameSegment(
    MyArrayList<string>& x,
    int xFrom,
    int xTo,
    MyArrayList<string>& y,
    int yFrom,
    int yTo
) {
    if (xTo - xFrom != yTo - yFrom)
        return false;

    for (int k = 0; k < xTo - xFrom; k++) {
        if (x.get(xFrom + k) != y.get(yFrom + k))
            return false;
    }

    return true;
}

static void appendSegment(
    string& out,
    MyArrayList<string>& lines,
    int from,
    int to
) {
    for (int k = from; k < to; k++)
        out += lines.get(k) + "\n";
}

// lines common to both sides stay outside the markers
static void appendConflict(
    string& out,
    MyArrayList<string>& ours, int o, int oEnd,
    MyArrayList<string>& theirs, int t, int tEnd
) {
    while (o < oEnd && t < tEnd && ours.get(o) == theirs.get(t)) {
        out += ours.get(o) + "\n";
        o++;
        t++;
    }

    int suffix = 0;

    while (suffix < oEnd - o && suffix < tEnd - t &&
        ours.get(oEnd - 1 - suffix) == theirs.get(tEnd - 1 - suffix))
        suffix++;

    out += "<<<<<<< ours\n";
    appendSegment(out, ours, o, oEnd - suffix);
    out += "=======\n";
    appendSegment(out, theirs, t, tEnd - suffix);
    out += ">>>>>>> theirs\n";
    appendSegment(out, ours, oEnd - suffix, oEnd);
}

static bool endsWithNewline(const string& content) {
    return content.empty() || content[content.size() - 1] == '\n';
}

string DiffEngine::mergeLines(
    const string& baseContent,
    const string& oursContent,
    const string& theirsContent,
    bool& hasConflict
) {
    MyArrayList<string> base;
    MyArrayList<string> ours;
    MyArrayList<string> theirs;

    splitLines(baseContent, base);
    splitLines(oursContent, ours);
    splitLines(theirsContent, theirs);

    MyArrayList<int> oursMatch;
    MyArrayList<int> theirsMatch;

    matcher.findMatch(base, ours, oursMatch);
    matcher.findMatch(base, theirs, theirsMatch);

    hasConflict = false;

    string result = "";

    int baseCount = base.size();

    int b = 0;
    int o = 0;
    int t = 0;

    while (true) {
        int s = b;

        while (s < baseCount &&
            !(oursMatch.get(s) >= 0 &&
                theirsMatch.get(s) >= 0))
            s++;

        int oEnd = (s < baseCount)
            ? oursMatch.get(s)
            : ours.size();

        int tEnd = (s < baseCount)
            ? theirsMatch.get(s)
            : theirs.size();

        if (sameSegment(base, b, s, ours, o, oEnd)) {
            appendSegment(result, theirs, t, tEnd);
        }
        else if (sameSegment(base, b, s, theirs, t, tEnd)) {
            appendSegment(result, ours, o, oEnd);
        }
        else if (sameSegment(ours, o, oEnd, theirs, t, tEnd)) {
            appendSegment(result, ours, o, oEnd);
        }
        else {
            hasConflict = true;

            appendConflict(result, ours, o, oEnd, theirs, t, tEnd);
        }

        if (s == baseCount)
            break;

        result += base.get(s) + "\n";

        b = s + 1;
        o = oEnd + 1;
        t = tEnd + 1;
    }

    // the side that changed the final newline (compared to base) wins
    bool newline = endsWithNewline(oursContent) == endsWithNewline(baseContent)
        ? endsWithNewline(theirsContent)
        : endsWithNewline(oursContent);

    if (!hasConflict && !newline && !result.empty())
        result.erase(result.size() - 1);

    return result;
}

string DiffEngine::mergeWithoutBase(
    const string& oursContent,
    const string& theirsContent,
    bool& hasConflict
) {
    MyArrayList<string> ours;
    MyArrayList<string> theirs;

    splitLines(oursContent, ours);
    splitLines(theirsContent, theirs);

    MyArrayList<int> match;
    matcher.findMatch(ours, theirs, match);

    hasConflict = false;
    string result = "";
    int o = 0;
    int t = 0;

    while (true) {
        int s = o;

        while (s < ours.size() && match.get(s) < 0)
            s++;

        int tEnd = (s < ours.size()) ? match.get(s) : theirs.size();

        if (s > o || tEnd > t) {
            hasConflict = true;
            appendConflict(result, ours, o, s, theirs, t, tEnd);
        }

        if (s == ours.size())
            break;

        result += ours.get(s) + "\n";
        o = s + 1;
        t = tEnd + 1;
    }

    if (!hasConflict && !endsWithNewline(oursContent) && !result.empty())
        result.erase(result.size() - 1);

    return result;
}
