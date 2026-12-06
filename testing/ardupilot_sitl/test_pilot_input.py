import unittest

from pilot_input import is_newer_sequence, to_manual_control, validate_pilot_input


class PilotInputTests(unittest.TestCase):
    def test_axis_mapping(self):
        self.assertEqual(
            to_manual_control(0.25, -0.5, 0.1, 0.75),
            {"x": -500, "y": 250, "z": 750, "r": 100},
        )

    def test_neutral_input(self):
        self.assertEqual(
            to_manual_control(0, 0, 0, 0),
            {"x": 0, "y": 0, "z": 0, "r": 0},
        )

    def test_rejects_out_of_range(self):
        with self.assertRaises(ValueError):
            to_manual_control(1.1, 0, 0, 0)

    def test_rejects_nan(self):
        with self.assertRaises(ValueError):
            validate_pilot_input(float("nan"), 0, 0, 0)

    def test_rejects_negative_throttle(self):
        with self.assertRaises(ValueError):
            validate_pilot_input(0, 0, 0, -0.1)

    def test_rejects_infinity(self):
        with self.assertRaises(ValueError):
            validate_pilot_input(float("inf"), 0, 0, 0)

    def test_rejects_boolean_values(self):
        with self.assertRaises(ValueError):
            validate_pilot_input(True, 0, 0, 0)

    def test_sequence_wrap(self):
        self.assertTrue(is_newer_sequence(0, 0xFFFFFFFF))
        self.assertFalse(is_newer_sequence(7, 7))
        self.assertFalse(is_newer_sequence(6, 7))


if __name__ == "__main__":
    unittest.main()
