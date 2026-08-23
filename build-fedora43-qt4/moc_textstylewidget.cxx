/****************************************************************************
** Meta object code from reading C++ file 'textstylewidget.h'
**
** Created by: The Qt Meta Object Compiler version 63 (Qt 4.8.7)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../textstylewidget.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'textstylewidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.7. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_TextStyleWidget[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: signature, parameters, type, tag, flags
      17,   16,   16,   16, 0x05,

 // slots: signature, parameters, type, tag, flags
      27,   16,   16,   16, 0x0a,
      44,   16,   16,   16, 0x0a,
      57,   16,   16,   16, 0x0a,
      74,   16,   16,   16, 0x0a,
      86,   16,   16,   16, 0x0a,
     101,   16,   16,   16, 0x0a,
     114,   16,   16,   16, 0x0a,
     125,   16,   16,   16, 0x0a,
     140,   16,   16,   16, 0x0a,

       0        // eod
};

static const char qt_meta_stringdata_TextStyleWidget[] = {
    "TextStyleWidget\0\0changed()\0updateContents()\0"
    "changeFont()\0setColor(QColor)\0alignLeft()\0"
    "alignHCenter()\0alignRight()\0alignTop()\0"
    "alignVCenter()\0alignBottom()\0"
};

void TextStyleWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        TextStyleWidget *_t = static_cast<TextStyleWidget *>(_o);
        switch (_id) {
        case 0: _t->changed(); break;
        case 1: _t->updateContents(); break;
        case 2: _t->changeFont(); break;
        case 3: _t->setColor((*reinterpret_cast< const QColor(*)>(_a[1]))); break;
        case 4: _t->alignLeft(); break;
        case 5: _t->alignHCenter(); break;
        case 6: _t->alignRight(); break;
        case 7: _t->alignTop(); break;
        case 8: _t->alignVCenter(); break;
        case 9: _t->alignBottom(); break;
        default: ;
        }
    }
}

const QMetaObjectExtraData TextStyleWidget::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject TextStyleWidget::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_TextStyleWidget,
      qt_meta_data_TextStyleWidget, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &TextStyleWidget::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *TextStyleWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *TextStyleWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_TextStyleWidget))
        return static_cast<void*>(const_cast< TextStyleWidget*>(this));
    return QWidget::qt_metacast(_clname);
}

int TextStyleWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void TextStyleWidget::changed()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}
QT_END_MOC_NAMESPACE
