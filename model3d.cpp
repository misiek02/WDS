#include "model3d.hh"

#include <Qt3DCore/QTransform>
#include <Qt3DExtras/QDiffuseSpecularMaterial>

Model3D::Model3D(Qt3DCore::QEntity *parent)
    : Qt3DCore::QEntity(parent)
{
    auto *mesh = new Qt3DRender::QMesh();
    mesh->setSource(QUrl(QStringLiteral("qrc:/assets/robot.obj")));

    // The exported model is Z-up and sits on z = 0; turn it Y-up and centre it.
    auto *transform = new Qt3DCore::QTransform();
    transform->setRotationX(-90.0f);
    transform->setTranslation(QVector3D(0.0f, -27.5f, 2.5f));

    auto *material = new Qt3DExtras::QDiffuseSpecularMaterial();
    material->setDiffuse(QColor(0x8c, 0x95, 0xa3));
    material->setAmbient(QColor(0x2a, 0x2f, 0x38));
    material->setSpecular(QColor(0x30, 0x33, 0x38));
    material->setShininess(20.0f);

    addComponent(mesh);
    addComponent(transform);
    addComponent(material);
}
