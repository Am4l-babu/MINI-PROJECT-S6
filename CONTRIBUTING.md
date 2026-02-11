# Contributing to AI Micro-Farming Digital Twin

Thank you for your interest in contributing! This document provides guidelines for contributing to the project.

## Code of Conduct

- Be respectful and inclusive
- Welcome newcomers and help them get started
- Focus on constructive feedback
- Respect different viewpoints and experiences

## How to Contribute

### Reporting Bugs

1. Check if the bug has already been reported in Issues
2. If not, create a new issue with:
   - Clear title and description
   - Steps to reproduce
   - Expected vs actual behavior
   - System information (OS, Python version, etc.)
   - Logs and error messages

### Suggesting Enhancements

1. Check existing issues and pull requests
2. Create an issue describing:
   - The enhancement and its benefits
   - Potential implementation approach
   - Any drawbacks or considerations

### Pull Requests

1. **Fork the repository**

2. **Create a feature branch**
   ```bash
   git checkout -b feature/your-feature-name
   ```

3. **Make your changes**
   - Follow the code style guidelines
   - Add tests if applicable
   - Update documentation

4. **Commit your changes**
   ```bash
   git commit -m "Add: Brief description of changes"
   ```

   Commit message format:
   - `Add:` for new features
   - `Fix:` for bug fixes
   - `Update:` for improvements
   - `Docs:` for documentation
   - `Refactor:` for code refactoring

5. **Push to your fork**
   ```bash
   git push origin feature/your-feature-name
   ```

6. **Create a Pull Request**
   - Provide clear title and description
   - Reference related issues
   - Include screenshots if applicable

## Code Style Guidelines

### Python

- Follow PEP 8 style guide
- Use meaningful variable and function names
- Add docstrings to functions and classes
- Use type hints where appropriate
- Keep functions focused and concise

Example:
```python
def calculate_growth_rate(temperature: float, humidity: float) -> float:
    """
    Calculate plant growth rate based on environmental conditions.

    Args:
        temperature: Temperature in Celsius
        humidity: Relative humidity percentage

    Returns:
        Growth rate as a float
    """
    # Implementation
    pass
```

### C/C++ (Firmware)

- Follow Google C++ Style Guide
- Use clear naming conventions
- Comment complex logic
- Keep functions under 50 lines when possible

### YAML Configuration

- Use 2 spaces for indentation
- Include comments for complex settings
- Group related settings together

## Testing

- Write unit tests for new features
- Ensure existing tests pass
- Test on actual hardware when possible
- Document test procedures

## Documentation

- Update README.md if needed
- Add/update docstrings
- Update API documentation
- Include usage examples

## Project Structure

Maintain the established directory structure:
- `firmware/` - Edge device code
- `fog-layer/` - Fog processing code
- `cloud-layer/` - Cloud services
- `digital-twin/` - 3D visualization
- `models/` - Predictive models
- `docs/` - Documentation
- `config/` - Configuration files

## Review Process

1. Maintainers will review your PR
2. Address any requested changes
3. Once approved, your PR will be merged

## Areas for Contribution

### High Priority
- Machine learning model improvements
- Additional sensor support
- Mobile app integration
- Energy optimization

### Medium Priority
- UI/UX improvements
- Additional documentation
- Performance optimization
- Test coverage

### Good First Issues
- Documentation improvements
- Bug fixes
- Code cleanup
- Example scripts

## Questions?

- Open an issue for questions
- Join discussions in existing issues
- Check documentation first

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

Thank you for contributing!
