/****************************************************************************
** Meta object code from reading C++ file 'effectwidget.h'
**
** Created by: The Qt Meta Object Compiler version 63 (Qt 4.8.7)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../effectwidget.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'effectwidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.7. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_EffectWidget[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: signature, parameters, type, tag, flags
      14,   13,   13,   13, 0x05,

 // slots: signature, parameters, type, tag, flags
      24,   13,   13,   13, 0x0a,
      52,   41,   13,   13, 0x0a,
      71,   65,   13,   13, 0x0a,
      89,   65,   13,   13, 0x0a,
     112,  107,   13,   13, 0x0a,
     131,  125,   13,   13, 0x0a,
     145,   13,   13,   13, 0x09,

       0        // eod
};

static const char qt_meta_stringdata_EffectWidget[] = {
    "EffectWidget\0\0changed()\0updateContents()\0"
    "effectType\0setType(int)\0color\0"
    "setColor1(QColor)\0setColor2(QColor)\0"
    "size\0setSize(int)\0alpha\0setTrans(int)\0"
    "sendChanged()\0"
};

void EffectWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        EffectWidget *_t = static_cast<EffectWidget *>(_o);
        switch (_id) {
        case 0: _t->changed(); break;
        case 1: _t->updateContents(); break;
        case 2: _t->setType((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->setColor1((*reinterpret_cast< const QColor(*)>(_a[1]))); break;
        case 4: _t->setColor2((*reinterpret_cast< const QColor(*)>(_a[1]))); break;
        case 5: _t->setSize((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 6: _t->setTrans((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 7: _t->sendChanged(); break;
        default: ;
        }
    }
}

const QMetaObjectExtraData EffectWidget::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject EffectWidget::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_EffectWidget,
      qt_meta_data_EffectWidget, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &EffectWidget::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *EffectWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *EffectWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_EffectWidget))
        return static_cast<void*>(const_cast< EffectWidget*>(this));
    return QWidget::qt_metacast(_clname);
}

int EffectWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void EffectWidget::changed()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}
QT_END_MOC_NAMESPACE
