#include "LineChange.h"

LineChange::LineChange() : type(UNCHANGED), text("") {
}

LineChange::LineChange(Type type, const string& text) : type(type), text(text) {
}

LineChange::Type LineChange::getType() const {
    return type;
}

const string& LineChange::getText() const {
    return text;
}
