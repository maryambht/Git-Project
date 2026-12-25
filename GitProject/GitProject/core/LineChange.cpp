#include "LineChange.h"

LineChange::LineChange() : type(UNCHANGED), text(""), noNewline(false) {
}

LineChange::LineChange(Type type, const string& text, bool noNewline)
    : type(type), text(text), noNewline(noNewline) {
}

LineChange::Type LineChange::getType() const {
    return type;
}

const string& LineChange::getText() const {
    return text;
}

bool LineChange::isMissingNewline() const {
    return noNewline;
}
