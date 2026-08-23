/****************************************************************************
** Meta object code from reading C++ file 'imageconfig.h'
**
** Created by: The Qt Meta Object Compiler version 63 (Qt 4.8.7)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../imageconfig.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'imageconfig.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.7. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_ImageConfig[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: signature, parameters, type, tag, flags
      13,   12,   12,   12, 0x05,

 // slots: signature, parameters, type, tag, flags
      23,   12,   12,   12, 0x0a,
      32,   12,   12,   12, 0x0a,
      49,   12,   12,   12, 0x0a,
      70,   12,   12,   12, 0x0a,

       0        // eod
};

static const char qt_meta_stringdata_ImageConfig[] = {
    "ImageConfig\0\0changed()\0update()\0"
    "setPosition(int)\0setFileName(QString)\0"
    "setOnSides(bool)\0"
};

void ImageConfig::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        ImageConfig *_t = static_cast<ImageConfig *>(_o);
        switch (_id) {
        case 0: _t->changed(); break;
        case 1: _t->update(); break;
        case 2: _t->setPosition((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->setFileName((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 4: _t->setOnSides((*reinterpret_cast< bool(*)>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObjectExtraData ImageConfig::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject ImageConfig::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_ImageConfig,
      qt_meta_data_ImageConfig, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &ImageConfig::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *ImageConfig::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *ImageConfig::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_ImageConfig))
        return static_cast<void*>(const_cast< ImageConfig*>(this));
    return QWidget::qt_metacast(_clname);
}

int ImageConfig::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    return _id;
}

// SIGNAL 0
void ImageConfig::changed()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}
QT_END_MOC_NAMESPACE
