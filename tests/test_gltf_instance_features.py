"""Node.ext_instance_features: a node's EXT_instance_features (per-instance feature ids of an
EXT_mesh_gpu_instancing node, what cesium-native writes for an i3dm batch table)."""
import json
import struct

import numpy as np
from cesium_native.gltf.reader import GltfReader


def instanced_glb(features):
    pos = np.array([[0, 0, 0], [1, 0, 0], [0, 1, 0]], np.float32)
    tr = np.array([[0, 0, 0], [5, 0, 0], [10, 0, 0]], np.float32)
    ids = np.array([2, 0, 1, 0], np.uint16)          # 3 ids, padded to 4 bytes
    bin_ = pos.tobytes() + tr.tobytes() + ids.tobytes()
    node = {"mesh": 0, "extensions": {
        "EXT_mesh_gpu_instancing": {"attributes": {"TRANSLATION": 1, "_FEATURE_ID_0": 2}}}}
    if features is not None:
        node["extensions"]["EXT_instance_features"] = {"featureIds": features}
    j = {
        "asset": {"version": "2.0"},
        "extensionsUsed": ["EXT_mesh_gpu_instancing", "EXT_instance_features"],
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [node],
        "meshes": [{"primitives": [{"attributes": {"POSITION": 0}, "mode": 0}]}],
        "accessors": [
            {"bufferView": 0, "componentType": 5126, "count": 3, "type": "VEC3",
             "min": [0, 0, 0], "max": [1, 1, 0]},
            {"bufferView": 1, "componentType": 5126, "count": 3, "type": "VEC3"},
            {"bufferView": 2, "componentType": 5123, "count": 3, "type": "SCALAR"},
        ],
        "bufferViews": [
            {"buffer": 0, "byteOffset": 0, "byteLength": 36},
            {"buffer": 0, "byteOffset": 36, "byteLength": 36},
            {"buffer": 0, "byteOffset": 72, "byteLength": 6},
        ],
        "buffers": [{"byteLength": len(bin_)}],
    }
    js = json.dumps(j).encode()
    js += b" " * ((4 - (len(js) % 4)) % 4)
    total = 12 + 8 + len(js) + 8 + len(bin_)
    return (struct.pack("<4sII", b"glTF", 2, total) + struct.pack("<I4s", len(js), b"JSON") + js
            + struct.pack("<I4s", len(bin_), b"BIN\0") + bin_)


def read(features):
    res = GltfReader().read_gltf(instanced_glb(features))
    assert res.model is not None, res.errors
    return res.model


def test_node_ext_instance_features():
    model = read([{"featureCount": 3, "attribute": 0, "propertyTable": 0, "label": "trees"},
                  {"featureCount": 3}])
    node = model.nodes[0]
    assert node.ext_mesh_gpu_instancing is not None
    ext = node.ext_instance_features
    assert ext is not None and len(ext.feature_ids) == 2, ext
    a, b = ext.feature_ids
    assert (a.feature_count, a.attribute, a.property_table, a.label) == (3, 0, 0, "trees")
    # no attribute: the implicit ids (the instance index); no table either
    assert b.feature_count == 3 and b.attribute is None and b.property_table is None


def test_node_without_ext_instance_features():
    assert read(None).nodes[0].ext_instance_features is None
