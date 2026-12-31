import unittest

import check_board_marker


def image(board=b"grilleye", layout=1, magic=b"GRLYBRD1"):
    """The first bytes of an app image with a marker, see lib/BoardMarker/BoardMarker.h."""
    return b"\xe9" + bytes(287) + magic + bytes([layout]) + board.ljust(15, b"\0")


class ReadBoardTest(unittest.TestCase):
    def test_reads_the_board(self):
        self.assertEqual(check_board_marker.read_board(image()), "grilleye")
        self.assertEqual(check_board_marker.read_board(image(b"diy") + bytes(5000)), "diy")

    def test_no_marker(self):
        self.assertIsNone(check_board_marker.read_board(bytes(5000)))
        self.assertIsNone(check_board_marker.read_board(image(magic=b"GRLYBRDX")))

    def test_too_short(self):
        self.assertEqual(len(image()), 312)
        self.assertIsNone(check_board_marker.read_board(image()[:311]))

    def test_unknown_layout(self):
        self.assertIsNone(check_board_marker.read_board(image(layout=2)))

    def test_unterminated_name(self):
        self.assertIsNone(check_board_marker.read_board(image(b"a" * 15)))

    def test_not_an_app_image(self):
        self.assertIsNone(check_board_marker.read_board(b"\xff" + image()[1:]))


if __name__ == "__main__":
    unittest.main()
