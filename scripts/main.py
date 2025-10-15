import pygame

def main() -> None:
    pygame.init()

    window: pygame.Surface = pygame.display.set_mode((480, 270), pygame.DOUBLEBUF, vsync=1)
    pygame.display.set_caption("CygamePrototype", "CygamePrototype");
    clock: pygame.time.Clock = pygame.time.Clock()

    running: bool = True
    while running:
        clock.tick()

        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

        window.fill(pygame.Color(255, 255, 255))

        pygame.display.flip()