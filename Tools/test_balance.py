"""Small regression cases. Run with python Tools/test_balance.py."""
import unittest
from balance import expected_damage, read_defaults, read_scoring, score


class DesignChecks(unittest.TestCase):
    def test_field_counts(self):
        self.assertEqual({k: len(v) for k, v in read_defaults().items()},
                         {"Character": 24, "NPC": 21, "Vehicle": 16})

    def test_character_thresholds(self):
        player = read_defaults()["Character"]
        for attr in ("Hunger", "Thirst", "Hygiene"):
            self.assertLess(0, player[attr + "Thres"])
            self.assertLess(player[attr + "Thres"], player[attr])
            self.assertLessEqual(player[attr], 1.0)
        self.assertLess(player["BodyTempLowThres"], player["BodyTemp"])
        self.assertLess(player["BodyTemp"], player["BodyTempHighThres"])

    def test_vehicle_capacity(self):
        car = read_defaults()["Vehicle"]
        for attr in ("HP", "Fuel", "Load"):
            self.assertGreaterEqual(car[attr], 0)
            self.assertLessEqual(car[attr], car["MAX" + attr])

    def test_preference_reverses(self):
        params = read_scoring()
        side = score(40, 60, *params)
        self.assertAlmostEqual(side, 0.56)
        self.assertGreater(score(70, 0, *params), side)
        self.assertLess(score(80, 0, *params), side)
        self.assertAlmostEqual(score(220 / 3, 0, *params), side)

    def test_score_boundaries(self):
        params = read_scoring()
        self.assertAlmostEqual(score(0, 0, *params), 0.6)
        self.assertAlmostEqual(score(100, 90, *params), 0)
        self.assertAlmostEqual(score(120, 180, *params), -0.4)
        with self.assertRaises(ValueError):
            score(10, 45, 0, 0.6, 0.4)

    def test_critical_hit_expectations(self):
        npc = read_defaults()["NPC"]
        crit = npc["CriticalChance"], npc["CriticalDamage"]
        self.assertAlmostEqual(expected_damage(npc["MeleeDamage"], *crit), 10.25)
        self.assertAlmostEqual(expected_damage(npc["RangedDamage"], *crit), 8.2)
        self.assertEqual(expected_damage(10, 0, 1.5), 10)
        self.assertEqual(expected_damage(10, 1, 1.5), 15)
        with self.assertRaises(ValueError):
            expected_damage(10, 1.1, 1.5)


if __name__ == "__main__":
    unittest.main(verbosity=2)
