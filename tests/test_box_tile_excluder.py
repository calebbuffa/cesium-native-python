"""BoxTileExcluder: construction and argument checks (the test of a tile needs a loaded tileset)."""
import numpy as np
import pytest

from cesium_native.tiles.selection import BoxTileExcluder, ITileExcluder, TilesetOptions

# ECEF to the [-1, 1] cube of an axis-aligned box of half sizes (2, 3, 4) centred on (10, 0, 0)
BOX = np.array([[0.5, 0, 0, -5.0], [0, 1 / 3, 0, 0], [0, 0, 0.25, 0]])


def test_one_box_or_several():
    one = BoxTileExcluder(BOX)
    assert isinstance(one, ITileExcluder) and len(one) == 1
    assert one.inside and not one.all
    three = BoxTileExcluder(np.stack([BOX, BOX, BOX]), inside=False, all=True)
    assert len(three) == 3 and not three.inside and three.all


def test_shape_is_checked():
    for bad in (np.zeros((4, 4)), np.zeros((2, 4, 3)), np.zeros(12)):
        with pytest.raises(ValueError):
            BoxTileExcluder(bad)


def test_it_goes_in_the_tileset_options():
    options = TilesetOptions()
    options.excluders = [BoxTileExcluder(BOX)]
    assert len(options.excluders) == 1
